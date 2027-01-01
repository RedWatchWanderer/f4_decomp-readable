// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiCamera.h"

// @f4 0x14129a070  game/interface/menus/LoadingMenu.cpp:1286
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_lambda_73a52c3e_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct LoadingMenu {
    char pad[0x1b0];
    NiCamera* pCamera;
    float fOffset;
};

struct lambda {
    const NiPoint3& testPt;
    LoadingMenu* __this;
    LoadingMenu* const& plmr;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14129a070
int lambda::operator()(float aDelta) const
{
    NiPoint3 extentTest = NiPoint3(aDelta - __this->fOffset, 0.0f, 0.0f) + testPt;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float fzeroTolerance = 0.00001f;
    plmr->pCamera->WorldPtToScreenPtNoClip(extentTest, screenX, screenY, fzeroTolerance);
    if (!(screenX >= 0.85f))
        return -1;
    return screenX > 0.85f;
}
}   // namespace ns_LoadingMenu_lambda_73a52c3e_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14129a210  game/interface/menus/LoadingMenu.cpp:1302
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_lambda_b87e4430_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct LoadingMenu {
    char pad[0x1b0];
    NiCamera* pCamera;
    float fOffset;         // 0x1b8
    float fZoomOffset;     // 0x1bc
    float fHeightOffset;   // 0x1c0
};

struct lambda {
    const NiPoint3& testPt;
    LoadingMenu* __this;
    LoadingMenu* const& plmr;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14129a210
int lambda::operator()(float aDelta) const
{
    NiPoint3 extentTest = NiPoint3(0.0f, 0.0f, aDelta - __this->fZoomOffset + __this->fHeightOffset) + testPt;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float fzeroTolerance = 0.00001f;
    plmr->pCamera->WorldPtToScreenPtNoClip(extentTest, screenX, screenY, fzeroTolerance);
    if (!(screenY >= 0.65f))
        return -1;
    return screenY > 0.65f;
}
}   // namespace ns_LoadingMenu_lambda_b87e4430_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14129a2e0  game/interface/menus/LoadingMenu.cpp:1310
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_lambda_2158f985_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS

static inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}


struct LoadingMenu {
    char pad[0x1b0];
    NiCamera* pCamera;
    float fOffset;         // 0x1b8
    float fZoomOffset;     // 0x1bc
    float fHeightOffset;   // 0x1c0
};

struct lambda {
    const NiPoint3& testPt;
    LoadingMenu* __this;
    LoadingMenu* const& plmr;
    int operator()(float aDelta) const;
};

// src: PC_PDB_2019 0x14129a2e0
int lambda::operator()(float aDelta) const
{
    NiPoint3 extentTest = NiPoint3(0.0f, 0.0f, aDelta + __this->fZoomOffset + __this->fHeightOffset) + testPt;
    float screenX = 0.0f;
    float screenY = 0.0f;
    const float fzeroTolerance = 0.00001f;
    plmr->pCamera->WorldPtToScreenPtNoClip(extentTest, screenX, screenY, fzeroTolerance);
    if (!(screenY >= 0.35f))
        return -1;
    return screenY > 0.35f;
}
}   // namespace ns_LoadingMenu_lambda_2158f985_operator_call
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
