// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x140602d10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESRace_AddDefaultHeadPartSimple {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSHeadPart;
class BGSTextureSet;
class TESNPC;
class BGSColorForm;
namespace BGSCharacterTint { namespace Template { class Groups; } }
namespace BGSCharacterMorph { class Group; class FacialBoneRegion; }

// src: PC_PDB_2019 (enum SEX, the per-sex index of TESRace's face data)
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// The body of the game's kept copy Find<BGSHeadPart*,BSTArrayHeapAllocator,BGSHeadPart*> (0x140609b70, TESRace.obj)
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t uiIndex = static_cast<uint32_t>(-1);
    for (uint32_t ui = 0; ui < arArray.size && uiIndex == static_cast<uint32_t>(-1); ++ui)
    {
        if (*(static_cast<T*>(arArray.data) + ui) == arValue)
            uiIndex = ui;
    }
    return uiIndex;
}

// The body of the game's kept copy BSTArray<BGSHeadPart*,BSTArrayHeapAllocator>::Add(const T&) (0x140567480)
template <class T>
uint32_t AddToArray(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray);
    const uint32_t uiIndex = arArray.AddUninitialized(kFunctor, arArray.capacity, sizeof(T));
    if (uiIndex != static_cast<uint32_t>(-1))
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(aValue);
    return uiIndex;
}

// src: PC_PDB_2019 TESRace (1752 bytes); only pFaceRelatedData (+0x698) is accessed here
class TESRace : public TESForm
{
public:
    // src: PC_PDB_2019 TESRace::FaceRelatedData (104 bytes)
    struct FaceRelatedData
    {
        FaceRelatedData();                                                                   // 0x14060c450
        void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

        BGSCharacterTint::Template::Groups* pTintingTemplate;                                // 0x00
        BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pFaceDetailsTextureSetsA;           // 0x08
        BGSTextureSet* pDefaultFaceDetailsTextureSet;                                        // 0x10
        BSTArray<TESNPC*, BSTArrayHeapAllocator>* pPresetNPCsA;                              // 0x18
        BSTArray<BGSColorForm*, BSTArrayHeapAllocator>* pAvailableHairColorsA;               // 0x20
        BGSColorForm* pDefaultHairColor;                                                     // 0x28
        BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>* pHeadPartsA;                          // 0x30
        BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroupsA;           // 0x38
        BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>* pFacialBoneRegionsA;  // 0x40
        BGSCharacterMorph::FacialBoneRegion* pNeckFatFacialBoneRegion;                       // 0x48
        NiPoint3 kNeckFatAdjustmentScales;                                                   // 0x50
        BSFixedString WrinkleMapPath;                                                        // 0x60
    };

    bool AddDefaultHeadPartSimple(SEX aeSex, BGSHeadPart* apPart);

    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];                                           // 0x698
};

// src: PC_PDB_2019 0x140602d10
bool TESRace::AddDefaultHeadPartSimple(SEX aeSex, BGSHeadPart* apPart)
{
    bool bAdded = false;
    if (apPart)
    {
        bAdded = true;
        if (pFaceRelatedData[aeSex])
        {
            if (pFaceRelatedData[aeSex]->pHeadPartsA)
            {
                bAdded = Find(*pFaceRelatedData[aeSex]->pHeadPartsA, apPart) == static_cast<uint32_t>(-1);
            }
        }
        else
        {
            pFaceRelatedData[aeSex] = new FaceRelatedData;
        }
        if (bAdded)
        {
            FaceRelatedData* pData = pFaceRelatedData[aeSex];
            if (!pData->pHeadPartsA)
            {
                void* pMemory = MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>), 0, false);
                pData->pHeadPartsA = pMemory ? new (pMemory) BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>() : 0;
            }
            AddToArray(*pData->pHeadPartsA, apPart);
        }
    }
    return bAdded;
}
}   // namespace ns_TESRace_AddDefaultHeadPartSimple
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140605ad0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESRace_ReadFacialBoneRegions {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Json {
enum ValueType { nullValue };
// The 40-byte JsonCpp value.
class Value {
  unsigned __int64 value;
  unsigned typeAndFlags;
  void *comments;
  size_t start, limit;

public:
  explicit Value(ValueType type = nullValue);
  ~Value();
  unsigned size() const;
  Value &operator[](unsigned index);
  const Value &operator[](unsigned index) const;
  const Value &operator[](const char *key) const;
  bool isMember(const char *key) const;
  unsigned asUInt() const;
  const char *asCString() const;
  float asFloat() const;
};
} // namespace Json

extern bool ReadJSONFile(const char *apFilename, Json::Value &arkData);
extern int FormatTextBuffer(char *apDest, size_t auiSize, const char *apFormat, ...);
extern const char *GetFaceTintCategoryName(int aSlot);

class BSFixedString {
public:
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(const char *apString);
  const char *pData;
};

class BGSLocalizedString {
public:
  void SetString(const char *apData);
  BSFixedString *pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

class BGSHeadPart {
public:
  enum HeadPartType { HEAD_PART_TYPE_COUNT = 10 };
  static const char *QHeadPartTypeName(HeadPartType aeType);
};

enum SEX { SEX_MALE, SEX_FEMALE, SEX_COUNT };

template <class T> static inline T *AllocateObject() {
  return static_cast<T *>(MemoryManager::Instance().Allocate(sizeof(T), 0, false));
}

static inline void DeallocateObject(void *apObject) { MemoryManager::Instance().Deallocate(apObject, false); }

template <class T> struct ArrayIterator {
  T *pItem;
  ArrayIterator(T *apItem) : pItem(apItem) {}
  bool operator!=(const ArrayIterator &arOther) const { return pItem != arOther.pItem; }
  void operator++() { ++pItem; }
  T &operator*() const { return *pItem; }
};

template <class T> __forceinline T *ArrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return array.size == 0 ? 0 : static_cast<T *>(array.data);
}

template <class T> __forceinline T *ArrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return array.size == 0 ? 0 : static_cast<T *>(array.data) + array.size;
}

template <class T> __forceinline unsigned ArrayAdd(BSTArray<T, BSTArrayHeapAllocator> &array, const T &item) {
  unsigned uiCapacity = array.capacity;
  unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), uiCapacity,
                                          sizeof(T));
  if (index != 0xffffffff)
    new (&static_cast<T *>(array.data)[index]) T(item);
  return index;
}

namespace BGSCharacterMorph {
struct Transform {
  NiPoint3 Position;
  NiPoint3 Rotation;
  NiPoint3 Scale;
};

struct TransformMinMax {
  Transform Minima;
  Transform Maxima;
};

struct BoneEntry {
  BSFixedString key;
  TransformMinMax *value;
  BoneEntry *next;
};

// The scatter table of a BSTHashMap<BSFixedString, TransformMinMax *>.
struct BoneTable {
  void *traits;
  unsigned policy, capacity, freeCount, lastFree;
  BoneEntry *sentinel;
  void *allocator;
  BoneEntry *entries;

  __forceinline BoneEntry *FindEntry(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
    BoneEntry *match = 0;
    if (entries) {
      BoneEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key.pData == key.pData) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(const BSFixedString &key, TransformMinMax *&out) const {
    BoneEntry *found = FindEntry(key);
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};

class FacialBoneRegion {
public:
  void RemoveAllBones();
  void AddBone(const BSFixedString &arcBone);

  Transform DefaultTransform;                              // 0x00
  BGSLocalizedString Name;                                 // 0x28
  BSFixedString AssociatedMorphGroup;                      // 0x30
  int AssociatedTintGroup;                                 // 0x38
  int AssociatedHeadPartType;                              // 0x3c
  BoneTable BoneMinMaxMap;                                 // 0x40
  BSTArray<unsigned, BSTArrayHeapAllocator> MorphSliders;  // 0x70
  unsigned uiID;                                           // 0x88
};
} // namespace BGSCharacterMorph

struct MorphTable {
  void *traits;
  unsigned policy, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  bool Empty() const { return capacity - freeCount == 0; }
};

extern const char *sexName[];

class TESRace : public TESForm {
public:
  struct FaceRelatedData {
    FaceRelatedData();
    void *pTintingTemplate;
    void *pFaceDetailsTextureSetsA;
    void *pDefaultFaceDetailsTextureSet;
    void *pPresetNPCsA;
    void *pAvailableHairColorsA;
    void *pDefaultHairColor;
    void *pHeadPartsA;
    void *pMorphGroupsA;
    BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> *pFacialBoneRegionsA;
    BGSCharacterMorph::FacialBoneRegion *pNeckFatFacialBoneRegion;
    NiPoint3 kNeckFatAdjustmentScales;
    BSFixedString WrinkleMapPath;
  };
  struct BodyMorphData {
    ~BodyMorphData();
    MorphTable BoneBaseScales;
    MorphTable BoneModifiers;
  };

  bool ReadFacialBoneRegions(SEX aeSex);
  BGSCharacterMorph::FacialBoneRegion *CreateFacialBoneRegion(SEX aeSex, unsigned auiID);

  __forceinline BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned auiID) {
    BGSCharacterMorph::FacialBoneRegion *pregion = 0;
    unsigned i = 0;
    FaceRelatedData **ppdata = pFaceRelatedData;
    for (; !pregion && i < SEX_COUNT; ++i, ++ppdata) {
      FaceRelatedData *pdata = *ppdata;
      if (pdata && pdata->pFacialBoneRegionsA) {
        BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> *pregions = pdata->pFacialBoneRegionsA;
        ArrayIterator<BGSCharacterMorph::FacialBoneRegion *> it(ArrayBegin(*pregions));
        ArrayIterator<BGSCharacterMorph::FacialBoneRegion *> end(ArrayEnd(*pregions));
        for (; it != end; ++it) {
          if ((*it)->uiID == auiID)
            pregion = *it;
          if (pregion)
            break;
        }
      }
    }
    return pregion;
  }

  char raceData[0x698 - sizeof(TESForm)];
  FaceRelatedData *pFaceRelatedData[2];  // 0x698
  BodyMorphData *pBodyMorphData[2];      // 0x6a8
};

static __forceinline void ReadPoint(const Json::Value &arkPoint, NiPoint3 &arPoint) {
  arPoint.x = arkPoint["x"].asFloat();
  arPoint.y = arkPoint["y"].asFloat();
  arPoint.z = arkPoint["z"].asFloat();
}

static __forceinline void ReadTransform(const Json::Value &arkTransform, BGSCharacterMorph::Transform &arTransform) {
  ReadPoint(arkTransform["Position"], arTransform.Position);
  ReadPoint(arkTransform["Rotation"], arTransform.Rotation);
  ReadPoint(arkTransform["Scale"], arTransform.Scale);
}

// src: PC_PDB_2019 0x140605ad0
bool TESRace::ReadFacialBoneRegions(SEX aeSex) {
  bool bresult = false;
  char cfile[260];
  FormatTextBuffer(cfile, sizeof(cfile), "Meshes\\Actors\\Character\\CharacterAssets\\%sFacialBoneRegions%s.txt",
                   GetFormEditorID(), sexName[aeSex]);
  Json::Value kdata;
  if (ReadJSONFile(cfile, kdata)) {
    if (!pFaceRelatedData[aeSex])
      pFaceRelatedData[aeSex] = new (AllocateObject<FaceRelatedData>()) FaceRelatedData;
    if (!pFaceRelatedData[aeSex]->pFacialBoneRegionsA)
      pFaceRelatedData[aeSex]->pFacialBoneRegionsA =
          new (AllocateObject<BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> >())
              BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>;
    for (unsigned i = 0; i < kdata.size(); ++i) {
      const Json::Value &kregion = kdata[i];
      const Json::Value &kname = kregion["Name"];
      const Json::Value &kid = kregion["ID"];
      BGSCharacterMorph::FacialBoneRegion *pregion = GetFacialBoneRegion(kid.asUInt());
      if (pregion) {
        pregion->RemoveAllBones();
      } else {
        pregion = CreateFacialBoneRegion(aeSex, kid.asUInt());
        pregion->Name.SetString(kname.asCString());
      }
      const Json::Value &kbones = kregion["BonesA"];
      for (unsigned j = 0; j < kbones.size(); ++j) {
        BGSCharacterMorph::TransformMinMax *pminMax = 0;
        const Json::Value &kbone = kbones[j];
        BSFixedString cbone(kbone["Bone"].asCString());
        pregion->AddBone(cbone);
        pregion->BoneMinMaxMap.Get(cbone, pminMax);
        ReadTransform(kbone["Minima"], pminMax->Minima);
        ReadTransform(kbone["Maxima"], pminMax->Maxima);
      }
      ReadTransform(kregion["Defaults"], pregion->DefaultTransform);
      if (kregion.isMember("AssociatedMorphGroup"))
        pregion->AssociatedMorphGroup = kregion["AssociatedMorphGroup"].asCString();
      if (kregion.isMember("AssociatedTintGroup")) {
        const char *pgroup = kregion["AssociatedTintGroup"].asCString();
        for (unsigned k = 0; k < 26; ++k) {
          if (_stricmp(pgroup, GetFaceTintCategoryName(k)) == 0) {
            pregion->AssociatedTintGroup = k;
            break;
          }
        }
      }
      if (kregion.isMember("AssociatedHeadPartType")) {
        const char *ptype = kregion["AssociatedHeadPartType"].asCString();
        for (unsigned k = 0; k < BGSHeadPart::HEAD_PART_TYPE_COUNT; ++k) {
          if (_stricmp(ptype, BGSHeadPart::QHeadPartTypeName(static_cast<BGSHeadPart::HeadPartType>(k))) == 0) {
            pregion->AssociatedHeadPartType = k;
            break;
          }
        }
      }
      if (kregion.isMember("AssociatedMorphSliders")) {
        const Json::Value &ksliders = kregion["AssociatedMorphSliders"];
        for (unsigned k = 0; k < ksliders.size(); ++k) {
          unsigned uislider = ksliders[k].asUInt();
          ArrayAdd(pregion->MorphSliders, uislider);
        }
      }
      if (kregion.isMember("IsNeckRegion"))
        pFaceRelatedData[aeSex]->pNeckFatFacialBoneRegion = pregion;
    }
    bresult = true;
  } else {
    BodyMorphData *pdata = pBodyMorphData[aeSex];
    if (pdata && pdata->BoneModifiers.Empty() && pdata->BoneBaseScales.Empty()) {
      pdata->~BodyMorphData();
      DeallocateObject(pdata);
      pBodyMorphData[aeSex] = 0;
    }
  }
  return bresult;
}
}   // namespace ns_TESRace_ReadFacialBoneRegions
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
