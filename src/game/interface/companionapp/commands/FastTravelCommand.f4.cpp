// Functions of game/interface/companionapp/commands/FastTravelCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NewOverloads.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "TESObjectREFR.h"

// @f4 0x1409f8790  game/interface/companionapp/commands/FastTravelCommand.cpp:75
namespace ns_FastTravelCommand_DoExecute {
template <class T, int N, class Policy> class BSStringT {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() {
    T *pData = pString;
    if (pData)
      operator delete[](pData);
  }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <unsigned int A, unsigned int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iHandle(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther)
      : iHandle(arOther.iHandle) {}
  unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class PipboyMapData {
public:
  BSPointerHandle<TESObjectREFR> GetTravelLocationRefr(unsigned int auiMarkerId) const;
};

class PipboyDataManager {
public:
  char pad0[0x7f0];
  PipboyMapData MapData;
};

extern "C" PipboyDataManager *BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

class PlayerCharacter {
public:
  void QueueFastTravel(BSPointerHandle<TESObjectREFR> ahTarget, bool abAllowAutoSave);
};

extern "C" PlayerCharacter *pPlayer;

class PipboyCommandResult {
public:
  virtual ~PipboyCommandResult();


  const unsigned int uiCommandId;
  const bool bSucceeded;
  const bool bShouldReply;
};

class FastTravelCommandResult : public PipboyCommandResult {
public:
  FastTravelCommandResult(unsigned int auiCommandId, bool abSucceeded,
                          bool abShouldReply, const BSString &arError);
  char pad10[0x18];
};

class PipboyCommand {
public:
  virtual ~PipboyCommand();
  virtual const PipboyCommandResult *DoExecute() = 0;

  unsigned int uiCommandId;
  char padC[0x1c];
};

class FastTravelCommand : public PipboyCommand {
public:
  virtual const PipboyCommandResult *DoExecute();

  unsigned int uiMarkerId;
};

// src: PC_PDB_2019 0x1409f8790
const PipboyCommandResult *FastTravelCommand::DoExecute() {
  BSPointerHandle<TESObjectREFR> locationHandle =
      BSTSingletonSDMBase_pinstanceS_PipboyDataManager->MapData.GetTravelLocationRefr(uiMarkerId);
  if (locationHandle.iHandle != BSUntypedPointerHandle_21_5_hNull.iHandle)
    pPlayer->QueueFastTravel(locationHandle, true);
  return new FastTravelCommandResult(uiCommandId, true, true, BSString());
}
}   // namespace ns_FastTravelCommand_DoExecute

// @f4 0x1409f8910  game/interface/companionapp/commands/FastTravelCommand.cpp:109
namespace ns_CheckHardcoreFastTravelCommand_DoExecute {
inline void FreeHeapMemory(void* memory)
{
    operator delete[](memory);
}

class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            FreeHeapMemory(pString);
    }

    void Set(const char* text, uint32_t maxLength);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

extern const char* sNoFastTravelSurvivalModeOfferToPlaceMarker_uValue_str;

bool nsPipboyMenu_CheckHardcoreFastTravel(uint32_t formID);

class FastTravelCommandResult
{
public:
    FastTravelCommandResult* FastTravelCommandResult_ctor(uint32_t commandID, bool succeeded, bool allowed, const BSStringT& message);
};

class CheckHardcoreFastTravelCommand
{
public:
    FastTravelCommandResult* DoExecute();

    void* vtable;
    uint32_t uiId;
    uint32_t unk0C;
    uint64_t pValidationResult;
    uint64_t pExecutionResult;
    uint64_t unk20;
    uint32_t uiMarkerId;
};

FastTravelCommandResult* CheckHardcoreFastTravelCommand::DoExecute()
{
    BSStringT fastTravelFailureMessage;
    bool bcanFastTravel = nsPipboyMenu_CheckHardcoreFastTravel(uiMarkerId);
    if (!bcanFastTravel)
        fastTravelFailureMessage.Set(sNoFastTravelSurvivalModeOfferToPlaceMarker_uValue_str, 0);
    FastTravelCommandResult* result = 0;
    void* memory = operator new(0x28);
    if (memory)
        result = static_cast<FastTravelCommandResult*>(memory)->FastTravelCommandResult_ctor(uiId, true, bcanFastTravel, fastTravelFailureMessage);
    return result;
}
}   // namespace ns_CheckHardcoreFastTravelCommand_DoExecute
