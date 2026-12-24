// Functions of game/interface/menus/CreationClubMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x140b46840
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CreationClubMenu_Call {
// src: PC_PDB_2019 0x140b46840
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol;

template <class T, int N, class P>
class BSStringT {
public:
  BSStringT(const T* apString) : pString(0), sLen(0), sSize(0) { Set(apString, 0); }
  ~BSStringT() {}
  BSStringT& operator=(BSStringT&& aOther) {
    T* pOld = pString;
    pString = aOther.pString;
    sLen = aOther.sLen;
    sSize = aOther.sSize;
    if (pOld)
      MemoryManager::Instance().Deallocate(pOld, false);
    return *this;
  }
  bool Set(const T* apString, uint64_t aLength);
  __forceinline void Assign(const T* apString) { *this = BSStringT(apString); }
  T* QBuffer() const { return pString; }
  const T* QString() const { const T* p = QBuffer(); return p ? p : ""; }
  bool operator==(const T* apRight) const {
    const T* apLeft = pString ? pString : "";
    if (apRight) {
      if (_stricmp(apLeft, apRight) != 0)
        return false;
    } else if (pString) {
      return false;
    }
    return true;
  }

  T* pString;
  uint16_t sLen;
  uint16_t sSize;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
};

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_TypeMask = 0x8F
  };

  class ObjectInterface {
  public:
    bool GetMember(void* apData, const char* apName, Value* apValue, bool abIsDisplayObject) const;
    void ObjectRelease(Value* apValue, void* apData);
  };

  union ValueUnion {
    int IValue;
    double NValue;
    bool BValue;
    const char* pString;
    const char** pStringManaged;
    void* pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }

  bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
  bool IsBool() const { return GetType() == VT_Boolean; }
  bool IsString() const { return GetType() == VT_String; }
  bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
  bool GetBool() const { return mValue.BValue; }
  int GetInt() const { return mValue.IValue; }
  double GetNumber() const { return mValue.NValue; }
  const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
  __forceinline void SetBoolean(bool abValue) {
    if (IsManagedValue())
      ReleaseManagedValue();
    mValue.BValue = abValue;
    Type = VT_Boolean;
  }
  bool GetMember(const char* apName, Value* apValue) const {
    return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
  }

  ObjectInterface* pObjectInterface;  // 0x00
  uint32_t Type;                      // 0x08
  ValueUnion mValue;                  // 0x10
  uint64_t DataAux;                   // 0x18
};

namespace FunctionHandler {
struct Params {
  Value* pRetVal;
  Movie* pMovie;
  Value* pThis;
  Value* pArgsWithThisRef;
  Value* pArgs;
  unsigned int ArgCount;
  void* pUserData;
};
}
}
}

struct VirtualKeyboardInfo {
  VirtualKeyboardInfo()
      : pStartingText(0), pDoneCallback(0), pCancelCallback(0), pUserParam(0), uiMaxChars(0x40), uiUnk24(0),
        bUnk28(false), bUnk29(false) {}

  const char* pStartingText;               // 0x00
  void (*pDoneCallback)(void*, const char*);  // 0x08
  void* pCancelCallback;                   // 0x10
  void* pUserParam;                        // 0x18
  uint32_t uiMaxChars;                     // 0x20
  uint32_t uiUnk24;                        // 0x24
  bool bUnk28;                             // 0x28
  bool bUnk29;                             // 0x29
};

class BSVirtualKeyboardDevice {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void Start(const VirtualKeyboardInfo* apInfo);
};

class BSInputDeviceManager {
public:
  BSVirtualKeyboardDevice* QVkeyboard();
};

class ControlMap {
public:
  void SetTextEntryMode(bool abEnable);
};

extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;
extern BSString CreationClub_CurrentCreation_at_98;
extern BSString CreationClub_strCurrentCreationId;

extern SettingT<INISettingCollection> sCClubOKSoundFile;
extern SettingT<INISettingCollection> sCClubCancelSoundFile;
extern SettingT<INISettingCollection> sCClubFocusSoundFile;
extern SettingT<INISettingCollection> sCClubTabLeftSoundFile;
extern SettingT<INISettingCollection> sCClubTabRightSoundFile;
extern SettingT<INISettingCollection> sCClubPopupSoundFile;

namespace UIUtils {
void PlayMenuSound(const char* apName);
}

namespace CreationClub {
void InitCreationClubMenu(Scaleform::GFx::Value& a, Scaleform::GFx::Value& b, Scaleform::GFx::Value& c);
void ConfirmCloseCC();
bool AttemptToCloseCreationClub();
bool AttemptLogin(const char* apName, const char* apPassword, bool abSave);
void PopulateEULA(bool abShow);
void AcceptLegalDocument(int aiDocument);
void CreateQuickAccount(Scaleform::GFx::Value& arValue, bool abA, bool abB);
void GetCreationDetails(const BSString& arId);
void OpenStoreDialog();
void PurchaseMod(BSString& arId);
void LoadThumbnail(Scaleform::GFx::Value& arValue);
void OnDisplayImage(Scaleform::GFx::Value& arValue);
void UnregisterImage(Scaleform::GFx::Value& arValue);
void QueueBundleDownload(Scaleform::GFx::Value& arValue);
void QueueCreationDownload(Scaleform::GFx::Value& arValue);
void VirtualKeyboardDone(void* apUser, const char* apText);
}

class CreationClubMenu {
public:
  virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
};

void CreationClubMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params) {
  switch (static_cast<int>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
      CreationClub::InitCreationClubMenu(params.pArgs[0], params.pArgs[1], params.pArgs[2]);
      break;
    case 1:
      CreationClub::ConfirmCloseCC();
      break;
    case 2:
      params.pRetVal->SetBoolean(CreationClub::AttemptToCloseCreationClub());
      break;
    case 3: {
      BSTSingletonSDMBase_pinstanceS_84->SetTextEntryMode(true);
      uint32_t uiArgCount = params.ArgCount;
      VirtualKeyboardInfo info;
      if (uiArgCount >= 1 && params.pArgs[0].IsString())
        info.pStartingText = params.pArgs[0].GetString();
      if (uiArgCount >= 2 && params.pArgs[1].IsBool())
        info.bUnk29 = params.pArgs[1].GetBool();
      info.uiMaxChars = 0x40;
      info.pDoneCallback = &CreationClub::VirtualKeyboardDone;
      info.uiUnk24 = 0x15e;
      BSTSingletonSDMBase_pinstanceS_116->QVkeyboard()->Start(&info);
      break;
    }
    case 4:
      BSTSingletonSDMBase_pinstanceS_84->SetTextEntryMode(false);
      break;
    case 7:
      CreationClub::AttemptLogin(params.pArgs[0].GetString(), params.pArgs[1].GetString(), false);
      break;
    case 8:
      CreationClub::PopulateEULA(false);
      break;
    case 9:
      CreationClub::AcceptLegalDocument(params.pArgs[0].GetInt());
      break;
    case 10:
      CreationClub::CreateQuickAccount(params.pArgs[0], params.pArgs[1].GetBool(), params.pArgs[2].GetBool());
      break;
    case 11:
      CreationClub_strCurrentCreationId.Assign(params.pArgs[0].GetString());
      CreationClub::GetCreationDetails(CreationClub_strCurrentCreationId);
      break;
    case 12:
      CreationClub::OpenStoreDialog();
      break;
    case 13:
      if (CreationClub_strCurrentCreationId == CreationClub_CurrentCreation_at_98.QString()) {
        BSTArray<BSString, BSScrapArrayAllocator> kButtonText;
        if (static_cast<int>(params.pArgs[0].GetNumber()) >= 0)
          CreationClub::PurchaseMod(CreationClub_strCurrentCreationId);
      }
      break;
    case 14:
      UIUtils::PlayMenuSound(sCClubCancelSoundFile.uValue.str);
      break;
    case 15:
      UIUtils::PlayMenuSound(sCClubOKSoundFile.uValue.str);
      break;
    case 16:
      UIUtils::PlayMenuSound(sCClubFocusSoundFile.uValue.str);
      break;
    case 17:
      UIUtils::PlayMenuSound(sCClubTabLeftSoundFile.uValue.str);
      break;
    case 18:
      UIUtils::PlayMenuSound(sCClubTabRightSoundFile.uValue.str);
      break;
    case 19:
      UIUtils::PlayMenuSound(sCClubPopupSoundFile.uValue.str);
      break;
    case 20:
      CreationClub::LoadThumbnail(*params.pArgs);
      break;
    case 22:
      CreationClub::OnDisplayImage(*params.pArgs);
      break;
    case 21:
      CreationClub::UnregisterImage(*params.pArgs);
      break;
    case 23: {
      Scaleform::GFx::Value isBundle;
      params.pArgs[0].GetMember("IsBundle", &isBundle);
      if (isBundle.GetBool())
        CreationClub::QueueBundleDownload(*params.pArgs);
      else
        CreationClub::QueueCreationDownload(*params.pArgs);
      break;
    }
  }
}
}   // namespace ns_CreationClubMenu_Call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b4df00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CreationClub_AddCreationInfoToMap {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The kit's BSFixedString is data only, so its constructor, destructor and QString are called by address.
extern BSFixedString* BSFixedString_ctor_void(BSFixedString* self);
extern void BSFixedString_dtor(BSFixedString* self);
extern const char* BSFixedString_QString(const BSFixedString* self);
// A BSFixedString that runs the game's constructor and destructor (the kit class declares neither).
class BSFixedStringObject : public BSFixedString {
public:
  BSFixedStringObject() { BSFixedString_ctor_void(this); }
  ~BSFixedStringObject() { BSFixedString_dtor(this); }
  const char* QString() const { return BSFixedString_QString(this); }
};

// bscore/bstarray.h: the kit's BSTArray template is an empty shell and BSScrapArray is only forward-declared there,
// so the members this function inlines are written here.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  ~BSScrapArray() {
    if (QBuffer()) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned auiStartIndex, unsigned auiCount) {
    T* pItem = static_cast<T*>(QBuffer()) + auiStartIndex;
    for (unsigned i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T* begin() { return size == 0 ? 0 : static_cast<T*>(QBuffer()); }
  T* end() { return size == 0 ? 0 : static_cast<T*>(QBuffer()) + size; }
};

// A heap string with a 16-bit length and capacity (bscore/bsstring.h); only c_str is used here.
template <class T>
class BSStringT {
public:
  const T* c_str() const { return pString ? pString : ""; }
  T* pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  class ObjectInterface {
  public:
    virtual ~ObjectInterface();
    void ObjectRelease(Value* val, void* pobj);
    bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
    Movie* pMovieRoot;
  };
  union ValueUnion {
    int IValue;
    unsigned UIValue;
    double NValue;
    bool BValue;
    const char* pString;
    void* pData;
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
  Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
  Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
  bool GetMember(const char* name, Value* pval) const {
    return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
  }
  bool SetMember(const char* name, const Value& val) {
    return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
  }
  ObjectInterface* pObjectInterface;
  unsigned Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform
// Scaleform::GFx::Movie::CreateObject as the call site passes it (the map has no proven name for it).
extern void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* self, Scaleform::GFx::Value* pvalue, const char* className,
                          const Scaleform::GFx::Value* pargs, unsigned nargs);

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apDestVal, const char* apInputString);
}

class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char* apFileName, unsigned auiMode, unsigned auiBufferSize);
  virtual ~BSSystemFileStorage();
  bool IsGood() const;
  char storage[0x38];
};

class TESFile {
public:
  bool GetChecked() const;
};
class TESDataHandler {
public:
  TESFile* GetListFile(const char* pname);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

extern char* BSstristr(char* apString1, const char* apString2);

// CreationClubPluginUtility::GetManifestFilepath and GetPluginFilesFromManifest, by address because their string
// arguments are declared with the constructing stand-in above.
extern void CreationClubPluginUtility_GetManifestFilepath(Scaleform::GFx::Value& arModDataObj, BSFixedStringObject& arManifestFile);
extern void CreationClubPluginUtility_GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedStringObject>& aPluginFiles);

namespace BSPlatform {
// One Creation Club entry as this function reads it; offsets from the listing, names from the keys they feed.
class BSCreation {
public:
  bool bUnknown00;
  bool bOwned;
  bool bIsBundle;
  BSStringT<char> strTitle;
  char pad18[0x10];
  BSStringT<char> strAuthor;
  char pad38[0x10];
  BSStringT<char> strThumbnailURL;
  unsigned __int64 uiThumbnailSize;
  char pad60[0x38];
  BSStringT<char> strContentId;
  char padA8[0x30];
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned __int64 uiNormalPrice;
  unsigned __int64 uiPrice;
};
}  // namespace BSPlatform

// The Creation Club menu's root object and its map of mod entries by content id.
extern Scaleform::GFx::Value CreationClub_ManagerObj;
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

namespace CreationClub {
void AddCreationInfoToMap(const BSPlatform::BSCreation& arModInfo);
}

// src: PC_PDB_2019 0x140b4df00
void CreationClub::AddCreationInfoToMap(const BSPlatform::BSCreation& arModInfo) {
  using Scaleform::GFx::Value;
  Value newObject;
  Value newValue;
  if (!CreationClub_CreationDataMap.GetMember(arModInfo.strContentId.c_str(), &newObject)) {
    Scaleform_GFx_Movie_CreateObject(CreationClub_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
    CreationClub_CreationDataMap.SetMember(arModInfo.strContentId.c_str(), newObject);
  }
  char strTitle[260];
  memset(strTitle, 0, sizeof(strTitle));
  strcpy_s(strTitle, sizeof(strTitle), arModInfo.strTitle.c_str());
  char* pPlatformTag = BSstristr(strTitle, " [PS4]");
  if (!pPlatformTag)
    pPlatformTag = BSstristr(strTitle, " [XB1]");
  if (pPlatformTag)
    *pPlatformTag = 0;
  newObject.SetMember("IsBundle", Value(arModInfo.bIsBundle));
  UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newValue, strTitle);
  newObject.SetMember("text", newValue);
  UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newValue, arModInfo.strAuthor.c_str());
  newObject.SetMember("author", newValue);
  UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newValue, arModInfo.strContentId.c_str());
  newObject.SetMember("contentId", newValue);
  newObject.SetMember("imageTextureName", newValue);
  newObject.SetMember("projectId", Value(arModInfo.iProjectId));
  newObject.SetMember("branchId", Value(arModInfo.iBranchId));
  newObject.SetMember("version", Value(arModInfo.iVersion));
  newObject.SetMember("fileSizeDisplay", Value(static_cast<double>(arModInfo.uiFileSize)));
  newObject.SetMember("fileSizeUpper", Value(static_cast<unsigned>(arModInfo.uiFileSize >> 32)));
  newObject.SetMember("fileSizeLower", Value(static_cast<unsigned>(arModInfo.uiFileSize)));
  if (!newObject.GetMember("imageLoadState", &newValue)) {
    newObject.SetMember("imageLoadState", Value(0.0));
    newObject.SetMember("thumbnailURL", Value(arModInfo.strThumbnailURL.c_str()));
    newObject.SetMember("thumbnailSize", Value(static_cast<double>(arModInfo.uiThumbnailSize)));
  }
  newObject.SetMember("owned", Value(arModInfo.bOwned));
  newObject.SetMember("onSale", Value(arModInfo.bOnSale));
  newObject.SetMember("price", Value(static_cast<double>(arModInfo.uiPrice)));
  newObject.SetMember("normalPrice", Value(static_cast<double>(arModInfo.uiNormalPrice)));
  BSFixedStringObject strmanifestName;
  CreationClubPluginUtility_GetManifestFilepath(newObject, strmanifestName);
  BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
  if (manifestFile.IsGood()) {
    newObject.SetMember("downloaded", Value(true));
    BSScrapArray<BSFixedStringObject> pluginFiles;
    CreationClubPluginUtility_GetPluginFilesFromManifest(manifestFile, pluginFiles);
    for (BSFixedStringObject* pFile = pluginFiles.begin(), *pEnd = pluginFiles.end(); pFile != pEnd; ++pFile) {
      TESFile* pListFile = BSTSingletonSDMBase_pinstanceS_17->GetListFile(pFile->QString());
      if (pListFile && pListFile->GetChecked())
        newObject.SetMember("installed", Value(true));
    }
  } else {
    newObject.SetMember("downloaded", Value(false));
    newObject.SetMember("installed", Value(false));
  }
}
}   // namespace ns_CreationClub_AddCreationInfoToMap
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b57310
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_b1f9f1be_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, kit flag-only Q5: destructor and QString)
class BSFixedString
{
public:
    ~BSFixedString();
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator)
template <class TIterElem>
class BSTArrayConstIterator
{
    template <class TArrItem, class TArrAlloc>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const TIterElem& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const TIterElem* apItem) : pCurrent(apItem) {}

    const TIterElem* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator)
template <class TIterElem>
class BSTArrayIterator : public BSTArrayConstIterator<TIterElem>
{
    template <class TArrItem, class TArrAlloc>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    TIterElem& operator*() const { return *const_cast<TIterElem*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(TIterElem* apItem) : BSTArrayConstIterator<TIterElem>(apItem) {}
};

// src: PDB 1.10.155 (class template BSTArray: kit BSTArray_inst.h omits Clear/destructor/iterator bodies)
template <class TArrElem, class TArrAlloc>
class BSTArray : protected TArrAlloc, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<TArrElem> begin()
    {
        return BSTArrayIterator<TArrElem>(size == 0 ? 0 : static_cast<TArrElem*>(this->QBuffer()));
    }
    BSTArrayIterator<TArrElem> end()
    {
        return BSTArrayIterator<TArrElem>(size == 0 ? 0 : static_cast<TArrElem*>(this->QBuffer()) + size);
    }

    void Clear(bool abFreeMemory)
    {
        TArrElem* pElement = static_cast<TArrElem*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~TArrElem();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray: base BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace Scaleform
{
// src: PDB 1.10.155 (class template NewOverrideBase)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the enumerations, the nested class ObjectInterface, the member union ValueUnion, the
// members, the constructor, the destructor, GetType, IsDisplayObject, GetMember and ReleaseManagedValue); the library forces
// GetType, IsDisplayObject, GetMember and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease, GetMember and pMovieRoot)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}
        // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* apValue, void* apData);
        // src: PC_PDB_2019 0x1420a8060
        bool GetMember(void* apData, const char* apName, Value* apMember, bool abDisplayObject) const;

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetMember(const char* apName, Value* apMember) const
    {
        return pObjectInterface->GetMember(mValue.pData, apName, apMember, IsDisplayObject());
    }

protected:
    // src: PDB 1.10.155 (the member union of the script value)
    union ValueUnion
    {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}
// src: PDB 1.10.155 (class BSSystemFile: the enumerations AccessMode and OpenMode with the enumerators used)
class BSSystemFile
{
public:
    enum AccessMode
    {
        AM_RDONLY = 0
    };

    enum OpenMode
    {
        OM_NONE = 0
    };
};

// src: PDB 1.10.155 (class BSSystemFileStorage: constructor, destructor, IsGood, layout)
class BSSystemFileStorage
{
public:
    // src: PC_PDB_2019 0x141b62a60
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode);
    // src: PC_PDB_2019 0x141b62ae0
    virtual ~BSSystemFileStorage();

    // src: PC_PDB_2019 0x141b62b10
    bool IsGood() const;

private:
    unsigned char gap0008[0x30];
};

namespace CreationClubPluginUtility
{
    // src: PC_PDB_2019 0x140b4b130
    void GetPluginFilesFromManifest(const BSSystemFileStorage& arFile, BSScrapArray<BSFixedString>& arFilesOut);
}

namespace CreationClub
{
    // src: PC_PDB_2019 0x140b51d80
    void AddCreationDataToPluginArray(const char* apPluginName, Scaleform::GFx::Value& arDataObj);
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// Mod library Scaleform::GFx::Value object with no shared-map name (src: PDB 1.10.155)
extern Scaleform::GFx::Value CreationClub_CreationDataMap;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_b1f9f1be5bfa667e5816c3fc5490d7a8
{
public:
    BSContainer::ForEachResult operator()(const char* apFilePath) const;

    char (&strcontentId)[260];
};

// src: PDB 1.10.155 0x140b57310 (the lambda's call operator)
BSContainer::ForEachResult lambda_b1f9f1be5bfa667e5816c3fc5490d7a8::operator()(const char* apFilePath) const
{
    Scaleform::GFx::Value modDataObj;
    const char* pFileName = strrchr(apFilePath, '/') + 1;
    const char* pDash = strrchr(pFileName, '-');
    const char* pExt = strrchr(apFilePath, '.');
    if (pDash && pExt && _stricmp(pExt, ".manifest") == 0)
    {
        strncpy_s(strcontentId, static_cast<size_t>((pDash - pFileName) + 1), pFileName, static_cast<size_t>(pDash - pFileName));
        if (CreationClub_CreationDataMap.GetMember(strcontentId, &modDataObj))
        {
            BSSystemFileStorage manifestFile(apFilePath, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
            if (manifestFile.IsGood())
            {
                BSScrapArray<BSFixedString> pluginFiles;
                CreationClubPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                for (BSTArrayIterator<BSFixedString> iter = pluginFiles.begin(), iterEnd = pluginFiles.end(); iter != iterEnd; ++iter)
                {
                    CreationClub::AddCreationDataToPluginArray((*iter).QString(), modDataObj);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_lambda_b1f9f1be_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
