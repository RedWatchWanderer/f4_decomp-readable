// ButtonHintData: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/BSGFxObject.h"
#include "types/BSFixedStringCS.h"

class BSFixedStringCS;
namespace Scaleform { namespace GFx { class Value; }}

class ButtonHintData : public BSGFxObject
{
public:
protected:
    void ReadValues();
public:
    ButtonHintData(const ButtonHintData &);
    ButtonHintData(const Scaleform::GFx::Value &);
    void ImportValues(const ButtonHintData &);
    void SetButtonText(const BSFixedStringCS &);
    void SetButtonDisabled(bool);
    void SetSecondaryButtonDisabled(bool);
    void SetButtonVisible(bool);
    void SetButtonFlashing(bool);
    void SetButtonIcons(const BSFixedStringCS &, const BSFixedStringCS &, const BSFixedStringCS &);
    ButtonHintData & operator=(const ButtonHintData &);
    BSFixedStringCS PCKey;   // 0x38
    BSFixedStringCS ButtonText;   // 0x40
    BSFixedStringCS XenonButton;   // 0x48
    BSFixedStringCS PSNButton;   // 0x50
    BSFixedStringCS SecondaryPCKey;   // 0x58
    BSFixedStringCS SecondaryXenonButton;   // 0x60
    BSFixedStringCS SecondaryPSNButton;   // 0x68
    unsigned int Justification;   // 0x70
    BSFixedStringCS CallbackFunction;   // 0x78
    BSFixedStringCS SecondaryCallbackFunction;   // 0x80
    BSFixedStringCS DynamicMovieClipName;   // 0x88
    bool HasSecondaryButton;   // 0x90
    bool bButtonDisabled;   // 0x91
    bool bSecondaryButtonDisabled;   // 0x92
    bool bButtonVisible;   // 0x93
    bool bButtonFlashing;   // 0x94
};   // size 0x98

static_assert(sizeof(ButtonHintData) == 0x98, "sizeof(ButtonHintData)");
static_assert(offsetof(ButtonHintData, PCKey) == 0x38, "offsetof(ButtonHintData, PCKey)");
static_assert(offsetof(ButtonHintData, ButtonText) == 0x40, "offsetof(ButtonHintData, ButtonText)");
static_assert(offsetof(ButtonHintData, XenonButton) == 0x48, "offsetof(ButtonHintData, XenonButton)");
static_assert(offsetof(ButtonHintData, PSNButton) == 0x50, "offsetof(ButtonHintData, PSNButton)");
static_assert(offsetof(ButtonHintData, SecondaryPCKey) == 0x58, "offsetof(ButtonHintData, SecondaryPCKey)");
static_assert(offsetof(ButtonHintData, SecondaryXenonButton) == 0x60, "offsetof(ButtonHintData, SecondaryXenonButton)");
static_assert(offsetof(ButtonHintData, SecondaryPSNButton) == 0x68, "offsetof(ButtonHintData, SecondaryPSNButton)");
static_assert(offsetof(ButtonHintData, Justification) == 0x70, "offsetof(ButtonHintData, Justification)");
static_assert(offsetof(ButtonHintData, CallbackFunction) == 0x78, "offsetof(ButtonHintData, CallbackFunction)");
static_assert(offsetof(ButtonHintData, SecondaryCallbackFunction) == 0x80, "offsetof(ButtonHintData, SecondaryCallbackFunction)");
static_assert(offsetof(ButtonHintData, DynamicMovieClipName) == 0x88, "offsetof(ButtonHintData, DynamicMovieClipName)");
static_assert(offsetof(ButtonHintData, HasSecondaryButton) == 0x90, "offsetof(ButtonHintData, HasSecondaryButton)");
static_assert(offsetof(ButtonHintData, bButtonDisabled) == 0x91, "offsetof(ButtonHintData, bButtonDisabled)");
static_assert(offsetof(ButtonHintData, bSecondaryButtonDisabled) == 0x92, "offsetof(ButtonHintData, bSecondaryButtonDisabled)");
static_assert(offsetof(ButtonHintData, bButtonVisible) == 0x93, "offsetof(ButtonHintData, bButtonVisible)");
static_assert(offsetof(ButtonHintData, bButtonFlashing) == 0x94, "offsetof(ButtonHintData, bButtonFlashing)");
