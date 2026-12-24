// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "BSFixedString.h"

// @f4 0x1403f7b20
namespace ns_TESObjectREFR_UpdateInDialogue {
class BGSScene;
class BGSSoundOutput;
class BSAudio;
class BSAudioManager;
class BSFixedString;
class BSISoundDescriptor;
class BSSoundHandle;
class DialogueItem;
class DialogueResponse;
class ExtraDataList;
class ExtraSayToTopicInfo;
class MenuTopicManager;
class NiAVObject;
class NiPoint3;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern class ExtraSayToTopicInfo *
ExtraDataList_GetSayToExtra(ExtraDataList const *self) throw();
extern class DialogueItem *ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList *self) throw();
extern class BSAudio &BSAudioManager_QInstance() throw();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition) throw();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData) throw();
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *self, class NiAVObject *apObj) throw();
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self,
                          class NiPoint3 const &arPos) throw();
extern bool BSSoundHandle_Play(BSSoundHandle *self) throw();
extern class BGSSoundOutput *TESTopicInfo_GetSoundOutputModel(TESTopicInfo const *self) throw();
extern char const *BSFixedString_QString(BSFixedString const *self) throw();
extern void TESObjectREFR_SpeakSoundHelper(TESObjectREFR *self, char const *apSoundFile,
                          class BSSoundHandle &arSoundHand,
                          class BGSSoundOutput *apOutputType,
                          class TESTopic *apTopic) throw();
extern bool DialogueItem_NextResponse(DialogueItem *self) throw();
extern class DialogueResponse *DialogueItem_GetCurrentResponse(DialogueItem const *self) throw();
extern bool DialogueItem_QOnLastResponse(DialogueItem const *self) throw();
extern void MenuTopicManager_SetCanSkip(MenuTopicManager *self, bool abSkip) throw();
extern void PlayerCharacter_StartDialogueRotation(PlayerCharacter *self, class TESObjectREFR *apRef,
                          bool abForce) throw();
extern void MenuTopicManager_StartCamera(MenuTopicManager *self) throw();
extern bool TESObjectREFR_Util_ExistInSameSpace(class TESObjectREFR const *apRef1,
                          class TESObjectREFR const *apRef2,
                          bool abSameIfSameLandData) throw();
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self,
                          unsigned int auiState) throw();
extern void MenuTopicManager_UpdateOutofDialogueMenuTimer(MenuTopicManager *self) throw();
extern void BGSScene_SetPlayerWalkAway(BGSScene *self, bool abFlag) throw();
extern bool MenuTopicManager_Initialize(MenuTopicManager *self,
                          class TESObjectREFR *apSpeaker, bool abForceGreet,
                          class TESTopicInfo *apGreetingInfo,
                          bool abSkipSpeakGreeting) throw();
extern void DialogueMenuUtils_CloseMenu() throw();
extern void MenuTopicManager_SetOutofDialogueMenuTimer(MenuTopicManager *self, float afTime) throw();
extern void MenuTopicManager_SpeakerShutMenu(MenuTopicManager *self, class TESObjectREFR *apRef,
                          class BGSScene *apCurrentScene,
                          bool abShutMenu) throw();

class NiPoint3 {
public:
  float x, y, z;
};
struct __declspec(align(16)) AlignedPoint : NiPoint3 {
  float w;
};
static inline float SquaredLength(__m128 point) {
  __m128 sq = _mm_mul_ps(point, point);
  __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
  sq = _mm_add_ss(sq, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  sq = _mm_add_ss(sq, yz);
  return _mm_cvtss_f32(_mm_shuffle_ps(sq, sq, 0));
}
class BSAudioManager {
public:
  char controls[0x20c];
  unsigned uiStateFlags;
  bool TestFlag(unsigned b) const { return (uiStateFlags >> b) & 1; }
};
class BSAudio : public BSAudioManager {};
class BSISoundDescriptor {
public:
  void *methods;
};
struct SoundFormBase {
  char form[32];
};
struct SoundForm : SoundFormBase, BSISoundDescriptor {};
class BSFixedString {
public:
  const char *data;
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(false), eState(0) {}
};
class DialogueResponse {
public:
  void *cText, *pAnimFaceArchType;
  unsigned short uiPercent;
  BSFixedString strVoice;
  void *pSpeakerIdle, *pListenIdle;
  SoundForm *pVoiceSound;
};
struct TOPIC_INFO_DATA {
  unsigned short otherFlags : 6, disallowSkip : 1, spare : 9;
};
class TESTopicInfo {
public:
  char form[0x44];
  TOPIC_INFO_DATA m_Data;
  bool DisallowsSkipping() const { return m_Data.disallowSkip; }
};
class DialogueItem {
public:
  char lResponses[24];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  void *pQuest, *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip;
};
class ExtraSayToTopicInfo {
public:
  char header[24];
  TESTopic *pTopic;
  DialogueItem *pItem;
  void *pExclusiveBranch;
  BSSoundHandle SoundHandle;
  void *pSoundOutput, *pCategory;
  float fVoiceTimer, fVoiceLengthTotal;
  bool bVoicePaused, bVoiceDone;
};
class BGSScene {
public:
  char form[0x28];
  unsigned m_uFlags;
  char scene[0x84];
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool OwnFlag(unsigned b) const { return (uiFlags >> b) & 1; }
  bool AllowWalkAway(unsigned b) const {
    return pTemplateScene ? pTemplateScene->OwnFlag(b) : OwnFlag(b);
  }
  bool TestFlag(unsigned b) const { return (m_uFlags >> b) & 1; }
};
class MenuTopicManager {
public:
  char state[0x2c];
  float fNotInMenuTimer;
  float timers[3];
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV,
      bLeaveMenuOpen, bShowhelpbutton;
};
class TESObjectREFR;
struct LoadedData {
  void *root;
  NiAVObject *data3D;
};
class TESObjectREFR {
public:
  virtual void ReservedSlot00();
  virtual void ReservedSlot01();
  virtual void ReservedSlot02();
  virtual void ReservedSlot03();
  virtual void ReservedSlot04();
  virtual void ReservedSlot05();
  virtual void ReservedSlot06();
  virtual void ReservedSlot07();
  virtual void ReservedSlot08();
  virtual void ReservedSlot09();
  virtual void ReservedSlot0A();
  virtual void ReservedSlot0B();
  virtual void ReservedSlot0C();
  virtual void ReservedSlot0D();
  virtual void ReservedSlot0E();
  virtual void ReservedSlot0F();
  virtual void ReservedSlot10();
  virtual void ReservedSlot11();
  virtual void ReservedSlot12();
  virtual void ReservedSlot13();
  virtual void ReservedSlot14();
  virtual void ReservedSlot15();
  virtual void ReservedSlot16();
  virtual void ReservedSlot17();
  virtual void ReservedSlot18();
  virtual void ReservedSlot19();
  virtual void ReservedSlot1A();
  virtual void ReservedSlot1B();
  virtual void ReservedSlot1C();
  virtual void ReservedSlot1D();
  virtual void ReservedSlot1E();
  virtual void ReservedSlot1F();
  virtual void ReservedSlot20();
  virtual void ReservedSlot21();
  virtual void ReservedSlot22();
  virtual void ReservedSlot23();
  virtual void ReservedSlot24();
  virtual void ReservedSlot25();
  virtual void ReservedSlot26();
  virtual void ReservedSlot27();
  virtual void ReservedSlot28();
  virtual void ReservedSlot29();
  virtual void ReservedSlot2A();
  virtual void ReservedSlot2B();
  virtual void ReservedSlot2C();
  virtual void ReservedSlot2D();
  virtual void ReservedSlot2E();
  virtual void ReservedSlot2F();
  virtual void ReservedSlot30();
  virtual void ReservedSlot31();
  virtual void ReservedSlot32();
  virtual void ReservedSlot33();
  virtual void ReservedSlot34();
  virtual void ReservedSlot35();
  virtual void ReservedSlot36();
  virtual void ReservedSlot37();
  virtual void ReservedSlot38();
  virtual void ReservedSlot39();
  virtual void ReservedSlot3A();
  virtual void ReservedSlot3B();
  virtual void ReservedSlot3C();
  virtual void ReservedSlot3D();
  virtual void ReservedSlot3E();
  virtual void ReservedSlot3F();
  virtual void ReservedSlot40();
  virtual void ReservedSlot41();
  virtual void ReservedSlot42();
  virtual void ReservedSlot43();
  virtual void ReservedSlot44();
  virtual void ReservedSlot45();
  virtual void ReservedSlot46();
  virtual void ReservedSlot47();
  virtual void ReservedSlot48();
  virtual void ReservedSlot49();
  virtual void ReservedSlot4A();
  virtual void ReservedSlot4B();
  virtual void ReservedSlot4C();
  virtual void ReservedSlot4D();
  virtual bool IsTalking();
  virtual void ReservedSlot4F();
  virtual void ReservedSlot50();
  virtual void UpdateSoundCallBack(bool);
  virtual void ReservedSlot52();
  virtual void ReservedSlot53();
  virtual void ReservedSlot54();
  virtual void ReservedSlot55();
  virtual void ReservedSlot56();
  virtual void ReservedSlot57();
  virtual void ReservedSlot58();
  virtual void ReservedSlot59();
  virtual void ReservedSlot5A();
  virtual void ReservedSlot5B();
  virtual BGSScene *GetCurrentScene();
  virtual void ReservedSlot5D();
  virtual bool UpdateInDialogue(DialogueResponse *apResponse, bool) throw();
  virtual void ReservedSlot5F();
  virtual void ReservedSlot60();
  virtual void StopCurrentDialogue(bool);
  char form[8];
  unsigned flags;
  bool TestFlag(unsigned b) const { return (flags >> b) & 1; }
  char referenceState[0xbc];
  AlignedPoint location;
  char transform[16];
  LoadedData *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_7;
extern float fAIInDialogueModeSlowDownPlayerDistance_uValue_str, fAIInDialogueCameraPlayerDistanceExit_uValue_str, fAIInDialogueModeWithPlayerDistance_uValue_str, fGameOutofDialogueCameraMenuTimer_uValue_str,
    fGameOutofDialogueMenuTimer_uValue_str;
extern __declspec(thread) TESObjectREFR *TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject *TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(etMemContextS_2) {
    etMemContextS_2 = value;
  }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
struct __declspec(align(16)) PackedPoint {
  float x, y, z, w;
  PackedPoint() {}
  __m128 packed() const { return _mm_load_ps(&x); }
};

static __forceinline float SqrDistance(PackedPoint &d, NiPoint3 a,
                                       const AlignedPoint &b) {
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  return SquaredLength(d.packed());
}

// src: PC_PDB_2019 0x1403f7b20
bool TESObjectREFR::UpdateInDialogue(DialogueResponse *apResponse,
                                     bool) throw() {
  MemoryContext context(114);
  ExtraSayToTopicInfo *extra = ExtraDataList_GetSayToExtra(spExtraList);
  bool played = false;
  DialogueItem *item = ExtraDataList_GetExtraSayToTopicDialogueItem(spExtraList);
  if (apResponse) {
    if (apResponse->pVoiceSound) {
      NiAVObject *object = 0;
      if (this == TESObjectREFR_pBackgroundLoadingRef)
        object = TESObjectREFR_pBackgroundLoading3D;
      else if (pLoadedData)
        object = pLoadedData->data3D;
      float dist = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), location);
      BSSoundHandle phan;
      BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), phan,
                    *static_cast<BSISoundDescriptor *>(apResponse->pVoiceSound),
                    dist, 16, 0);
      if (object)
        BSSoundHandle_SetObjectToFollow(&phan, object);
      else
        BSSoundHandle_SetPosition(&phan, location);
      BSSoundHandle_Play(&phan);
    }
    BSSoundHandle soundHand;
    StopCurrentDialogue(false);
    BGSSoundOutput *output = 0;
    TESTopic *topic;
    if (item) {
      if (item->pInfo)
        output = TESTopicInfo_GetSoundOutputModel(item->pInfo);
      topic = item->pTopic;
    } else
      topic = 0;
    TESObjectREFR_SpeakSoundHelper(this, BSFixedString_QString(&apResponse->strVoice), soundHand, output,
                  topic);
    extra = ExtraDataList_GetSayToExtra(spExtraList);
    played = true;
    if (extra) {
      DialogueItem_NextResponse(extra->pItem);
      extra->bVoiceDone = false;
      extra->fVoiceTimer = -1.0f;
      extra->SoundHandle = soundHand;
    }
  } else
    UpdateSoundCallBack(true);
  float fraction = 0.8f;
  bool defaultPercent = true;
  if (item && DialogueItem_GetCurrentResponse(item)) {
    unsigned short percent = DialogueItem_GetCurrentResponse(item)->uiPercent;
    if (percent) {
      fraction = percent * 0.01f;
      defaultPercent = false;
    }
  }
  if (BSTSingletonSDMBase_pinstanceS_7->bMenuOpen && !BSTSingletonSDMBase_pinstanceS_7->bCanSkip &&
      (BSAudioManager_QInstance().TestFlag(5) ||
       ((!item || !item->pInfo->DisallowsSkipping()) &&
        ((item && item->bCanSkip) || !extra ||
         (extra->fVoiceTimer <= 0.0f &&
          (!IsTalking() || (extra->fVoiceTimer > 0.0f &&
                            extra->fVoiceTimer <
                                extra->fVoiceLengthTotal -
                                    extra->fVoiceLengthTotal * fraction)))))) &&
      (!item || !defaultPercent || item->bCanSkip || DialogueItem_QOnLastResponse(item))) {
    MenuTopicManager_SetCanSkip(BSTSingletonSDMBase_pinstanceS_7, true);
    if (item)
      item->bCanSkip = true;
    PlayerCharacter_StartDialogueRotation(pPlayer_2, 0, false);
    MenuTopicManager_StartCamera(BSTSingletonSDMBase_pinstanceS_7);
  }
  PlayerCharacter *player = pPlayer_2;
  float square = FLT_MAX;
  if (player && !player->TestFlag(11) && !player->TestFlag(5) &&
      TESObjectREFR_Util_ExistInSameSpace(this, player, true))
    square = SquaredLength(
        _mm_sub_ps(_mm_load_ps(&player->location.x), _mm_load_ps(&location.x)));
  if (square < fAIInDialogueModeSlowDownPlayerDistance_uValue_str * fAIInDialogueModeSlowDownPlayerDistance_uValue_str &&
      !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 12))
    BSTSingletonSDMBase_pinstanceS_7->bMenuSlow = true;
  else
    BSTSingletonSDMBase_pinstanceS_7->bMenuSlow = false;
  float limit =
      PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 12) ? fAIInDialogueCameraPlayerDistanceExit_uValue_str : fAIInDialogueModeWithPlayerDistance_uValue_str;
  PackedPoint delta;
  if (BSTSingletonSDMBase_pinstanceS_7->fNotInMenuTimer > 0.0f && GetCurrentScene()) {
    if (!GetCurrentScene()->AllowWalkAway(6))
      MenuTopicManager_UpdateOutofDialogueMenuTimer(BSTSingletonSDMBase_pinstanceS_7);
    if (BSTSingletonSDMBase_pinstanceS_7->fNotInMenuTimer <= 0.0f)
      BGSScene_SetPlayerWalkAway(GetCurrentScene(), true);
    else if (SqrDistance(delta, BSTSingletonSDMBase_pinstanceS_7->CenterPoint,
                         pPlayer_2->location) <= limit * limit) {
      MenuTopicManager_Initialize(BSTSingletonSDMBase_pinstanceS_7, this, false, 0, false);
      BSTSingletonSDMBase_pinstanceS_7->bShowhelpbutton = true;
    }
  }
  if (!BSTSingletonSDMBase_pinstanceS_7->bShutMenu && GetCurrentScene()) {
    if (!GetCurrentScene()->TestFlag(9) &&
        SqrDistance(delta, BSTSingletonSDMBase_pinstanceS_7->CenterPoint,
                    pPlayer_2->location) > limit * limit) {
      if (!GetCurrentScene()->AllowWalkAway(6))
        BGSScene_SetPlayerWalkAway(GetCurrentScene(), true);
      else if (BSTSingletonSDMBase_pinstanceS_7->fNotInMenuTimer <= 0.0f) {
        DialogueMenuUtils_CloseMenu();
        MenuTopicManager_SetOutofDialogueMenuTimer(BSTSingletonSDMBase_pinstanceS_7, PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 12)
                                         ? fGameOutofDialogueCameraMenuTimer_uValue_str
                                         : fGameOutofDialogueMenuTimer_uValue_str);
      }
    }
  } else {
    MenuTopicManager *manager = BSTSingletonSDMBase_pinstanceS_7;
    MenuTopicManager_SpeakerShutMenu(manager, this, pPlayer_2->GetCurrentScene(), true);
  }
  return played;
}
}   // namespace ns_TESObjectREFR_UpdateInDialogue

// @f4 0x140401df0
namespace ns_TESObjectREFR_GetLookingAtLocation {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }
    bool operator==(const NiPoint3& arPoint) const { return x == arPoint.x && y == arPoint.y && z == arPoint.z; }
    bool operator!=(const NiPoint3& arPoint) const { return !operator==(arPoint); }

    float x;
    float y;
    float z;
};

// A NiPoint3 padded to 16 bytes for SIMD math.
__declspec(align(16)) class NiPoint3A
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3A(__m128 aVector) { _mm_store_ps(&x, aVector); }

    NiPoint3A operator+(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x))); }
    operator NiPoint3() const { return NiPoint3(x, y, z); }

    float x;
    float y;
    float z;
    float w;
};

class NiAVObject
{
public:
    uint8_t ucObjectData[0xa0];
    NiPoint3 kWorldTranslate;
    float fWorldScale;
    NiPoint3 kPreviousWorldTranslate;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShapes, bool abDepthFirst);
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
};

extern BSFixedString FixedStrings_strLookAtNode;
extern const NiPoint3 NiPoint3_ZERO_2;

class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual NiPoint3 GetLookingAtLocation() const;

    uint8_t ucFormAndReferenceData[0xb8];
    OBJ_REFR data;
};

// src: PC_PDB_2019 0x140401df0
NiPoint3 TESObjectREFR::GetLookingAtLocation() const
{
    if (Get3D())
    {
        NiAVObject* pLookingAt = BSUtilities::GetObjectByName(Get3D(), FixedStrings_strLookAtNode, true, true);
        if (pLookingAt)
            return pLookingAt->kWorldTranslate;
    }
    if (Get3D() && Get3D()->kPreviousWorldTranslate != NiPoint3_ZERO_2)
        return Get3D()->kPreviousWorldTranslate;
    return data.Location + NiPoint3A((GetBoundMin() + GetBoundMax()) * 0.5f);
}
}   // namespace ns_TESObjectREFR_GetLookingAtLocation
