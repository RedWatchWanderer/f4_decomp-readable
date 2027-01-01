// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "shared/BSISoundOutputModel.h"
#include "NiPointer.h"
#include "types/BGSSoundOutput.h"

// @f4 0x140ec58c0  game/ai/PlayerCharacter.cpp:5121
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void *GetRTTI() const;
    virtual void *IsFadeNode();
    virtual NiNode *IsNode();
    char objectData[0x120 - 8];
};


template <class T> struct NiTObjectArray {
    void *vtbl;
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short GetSize() const { return m_usSize; }
    T &GetAt(unsigned int i) { return m_pBase[i]; }
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_children;
};


namespace BGSAudio {
const BGSSoundOutput *QPlayer3rdOtherOutputModel();
}

class BSAudioManager {
public:
    void RegisterObjectOutputOverride(const NiAVObject *apObj, const BSISoundOutputModel *apAlternateOutput);
    void SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc);
};
class BSAudio : public BSAudioManager {};

extern BSAudio &BSAudioManager_QInstance();  // BSAudioManager::QPlatformInstance
extern const BGSSoundOutput *BGSAudio_QPlayer1stVoiceOutputModel();
extern const BGSSoundOutput *BGSAudio_QPlayer1stOtherOutputModel();
extern const BGSSoundOutput *BGSAudio_QPlayer3rdVoiceOutputModel();

namespace {

inline NiAVObject *GetFirstChild(NiAVObject *apObj) {
    if (!apObj) return 0;
    NiNode* node = apObj->IsNode();
    if (!node || node->m_children.GetSize() <= 0) return 0;
    return node->m_children.GetAt(0);
}

// src: PC_PDB_2019 0x140ec58c0
void SetupPlayerAudioOverrides(NiAVObject *apFirst, NiAVObject *apThird, const NiPoint3 &arLoc) {
    const BGSSoundOutput *p1stVoiceOPM = BGSAudio_QPlayer1stVoiceOutputModel();
    const BGSSoundOutput *p1stOtherOPM = BGSAudio_QPlayer1stOtherOutputModel();
    const BGSSoundOutput *p3rdVoiceOPM = BGSAudio_QPlayer3rdVoiceOutputModel();
    const BGSSoundOutput *p3rdOtherOPM = BGSAudio::QPlayer3rdOtherOutputModel();
    if (!p1stVoiceOPM)
        p1stVoiceOPM = p1stOtherOPM;
    else if (!p1stOtherOPM)
        p1stOtherOPM = p1stVoiceOPM;
    if (!p3rdVoiceOPM)
        p3rdVoiceOPM = p3rdOtherOPM;
    else if (!p3rdOtherOPM)
        p3rdOtherOPM = p3rdVoiceOPM;

    NiAVObject *pFirstChild = GetFirstChild(apFirst);
    NiAVObject *pfirstVoice = pFirstChild ? pFirstChild : apFirst;
    NiAVObject *pThirdChild = GetFirstChild(apThird);
    NiAVObject *pthirdVoice = pThirdChild ? pThirdChild : apThird;

    if (p1stVoiceOPM) {
        BSAudioManager_QInstance().RegisterObjectOutputOverride(pfirstVoice, p1stVoiceOPM);
        BSAudioManager_QInstance().RegisterObjectOutputOverride(apFirst, p1stOtherOPM);
    }
    if (p3rdVoiceOPM) {
        BSAudioManager_QInstance().RegisterObjectOutputOverride(pthirdVoice, p3rdVoiceOPM);
        BSAudioManager_QInstance().RegisterObjectOutputOverride(apThird, p3rdOtherOPM);
    }
    BSAudioManager_QInstance().SetLocationOverride(pfirstVoice, NiPoint3A(arLoc));
    BSAudioManager_QInstance().SetLocationOverride(apFirst, NiPoint3A(arLoc));
}

}  // namespace
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
