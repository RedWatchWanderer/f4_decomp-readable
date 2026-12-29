// DialogueResponse: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSFixedStringCS.h"

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSoundDescriptorForm;
class TESIdleForm;

class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);

    BSFixedStringCS cText;   // 0x0
    BGSKeyword *pAnimFaceArchType;   // 0x8
    unsigned short uiPercent;   // 0x10
    BSFixedString strVoice;   // 0x18
    TESIdleForm *pSpeakerIdle;   // 0x20
    TESIdleForm *pListenIdle;   // 0x28
    BGSSoundDescriptorForm *pVoiceSound;   // 0x30
    bool bUseEmotion;   // 0x38
    bool bSoundLip;   // 0x39
    bool bEndonSceneEnd;   // 0x3a
};   // 0x40
