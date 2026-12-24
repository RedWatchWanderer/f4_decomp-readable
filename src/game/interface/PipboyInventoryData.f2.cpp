// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "BSFixedString.h"

// @f4 0x140c0b750
namespace ns_PipboyInventoryUtils_GetComparisonDiff {
// src: PC_PDB_2019 0x140c0b750
// Thresholds live in a table (0x18-byte stride); 1.0 appears twice, so they are data, not literals.
extern float fItemCompare_Worse3Ratio_uValue_str; // 0.6
extern float fItemCompare_Worse2Ratio_uValue_str; // 0.8
extern float fItemCompare_Worse1Ratio_uValue_str; // 1.0
extern float fItemCompare_Better3Ratio_uValue_str; // 1.4
extern float fItemCompare_Better2Ratio_uValue_str; // 1.2
extern float fItemCompare_Better1Ratio_uValue_str; // 1.0

namespace PipboyInventoryUtils
{
enum COMPARISON_DIFF { V_m3 = -3, V_m2 = -2, V_m1 = -1, V0 = 0, V1 = 1, V2 = 2, V3 = 3 };
COMPARISON_DIFF GetComparisonDiff(float aItemVal, float aCompareVal);
}

PipboyInventoryUtils::COMPARISON_DIFF PipboyInventoryUtils::GetComparisonDiff(float aItemVal, float aCompareVal)
{
    COMPARISON_DIFF eDiff = V0;
    if (aCompareVal == 0.0f)
    {
        if (aItemVal != 0.0f)
            eDiff = V3;
    }
    else
    {
        float fRatio = aItemVal / aCompareVal;
        if (fRatio < fItemCompare_Worse3Ratio_uValue_str)
            eDiff = V_m3;
        else if (fRatio < fItemCompare_Worse2Ratio_uValue_str)
            eDiff = V_m2;
        else if (fRatio < fItemCompare_Worse1Ratio_uValue_str)
            eDiff = V_m1;
        else if (fRatio > fItemCompare_Better3Ratio_uValue_str)
            eDiff = V3;
        else if (fRatio > fItemCompare_Better2Ratio_uValue_str)
            eDiff = V2;
        else if (fRatio > fItemCompare_Better1Ratio_uValue_str)
            eDiff = V1;
    }
    return eDiff;
}
}   // namespace ns_PipboyInventoryUtils_GetComparisonDiff

// @f4 0x140c130e0
namespace ns_SetDamageComparisonDifference {
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitive : PipboyValue {
  T value;
  void set(T next) {
    if (value != next) {
      value = next;
      NotifyChange();
    }
  }
};
typedef const char *Key;
struct ValueEntry {
  Key key;
  PipboyValue *value;
  ValueEntry *next;
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, Key, unsigned);
struct MemberMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  ValueEntry *sentinel;
  void *allocation;
  ValueEntry *entries;

  bool find(const Key &key, ValueEntry *&result) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    if (entries) {
      ValueEntry *entry = entries + (static_cast<size_t>(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            return result != 0;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return false;
  }
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    PipboyValue *value = 0;
    ValueEntry *entry = 0;
    if (find(key, entry))
      value = entry->value;
    return static_cast<PipboyPrimitive<T> *>(value);
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    return members.get<T>(key);
  }
};
extern Key PipboyInventoryData_ValueKeySC, PipboyInventoryData_DifferenceKeySC, PipboyInventoryData_DiffRatingKeySC;
extern unsigned InventoryUserUIUtils_GetNumDamagePositions();
extern PipboyObject *GetItemCardDamageEntry_PipboyObject_u_int(PipboyObject *, unsigned);
extern int PipboyInventoryUtils_GetComparisonDiff(float, float);

void SetDamageComparisonDifference_PipboyObject_PipboyObject(PipboyObject *current, PipboyObject *comparison) {
  float total = 0.0f, previous = 0.0f;
  for (unsigned i = 0; i < InventoryUserUIUtils_GetNumDamagePositions(); ++i) {
    PipboyObject *a = GetItemCardDamageEntry_PipboyObject_u_int(current, i + 1);
    if (a)
      total += a->get<float>(PipboyInventoryData_ValueKeySC)->value;
    PipboyObject *b = GetItemCardDamageEntry_PipboyObject_u_int(comparison, i + 1);
    if (b)
      previous += b->get<float>(PipboyInventoryData_ValueKeySC)->value;
  }
  for (unsigned i = 0; i < InventoryUserUIUtils_GetNumDamagePositions(); ++i) {
    PipboyObject *a = GetItemCardDamageEntry_PipboyObject_u_int(current, i + 1);
    if (a) {
      PipboyPrimitive<float> *difference = a->get<float>(PipboyInventoryData_DifferenceKeySC);
      PipboyPrimitive<int> *rating = a->get<int>(PipboyInventoryData_DiffRatingKeySC);
      if (difference && rating) {
        difference->set(total - previous);
        rating->set(PipboyInventoryUtils_GetComparisonDiff(total, previous));
      }
    }
  }
}
}   // namespace ns_SetDamageComparisonDifference

// @f4 0x140c133a0
namespace ns_InitResistComparisonDifference {
// src: PC_PDB_2019 0x140c133a0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x10];
    PipboyMemberMap Members;   // +0x18
};

namespace InventoryUserUIUtils
{
    unsigned int GetNumDamagePositions();
}

PipboyObject* GetItemCardDamageEntry_PipboyObject_u_int(PipboyObject* apItemObj, unsigned int auiIndex);   // GetItemCardDamageEntry

extern "C" BSFixedString PipboyInventoryData_ValueKeySC;   // damage value member
extern "C" BSFixedString PipboyInventoryData_DifferenceKeySC;   // difference member
extern "C" BSFixedString PipboyInventoryData_DiffRatingKeySC;   // difference state member

namespace
{
void InitResistComparisonDifference(PipboyObject* apItemObj)
{
    for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions();) {
        PipboyObject* pEntry = GetItemCardDamageEntry_PipboyObject_u_int(apItemObj, ++i);
        if (pEntry) {
            const float fValue = pEntry->GetPrimitiveMember<float>(PipboyInventoryData_ValueKeySC)->Value;
            PipboyPrimitiveValue<float>* pDifference = pEntry->GetPrimitiveMember<float>(PipboyInventoryData_DifferenceKeySC);
            PipboyPrimitiveValue<unsigned int>* pState = pEntry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_DiffRatingKeySC);
            if (pDifference && pState) {
                pDifference->SetValue(fValue);
                pState->SetValue(fValue == 0.0f ? 0 : 3);
            }
        }
    }
}
}
}   // namespace ns_InitResistComparisonDifference

// @f4 0x140c135b0
namespace ns_SetResistComparisonDifference {
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitive : PipboyValue {
  T value;
  void set(T next) {
    if (value != next) {
      value = next;
      NotifyChange();
    }
  }
};
typedef const char *Key;
struct ValueEntry {
  Key key;
  PipboyValue *value;
  ValueEntry *next;
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, Key, unsigned);
struct MemberMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  ValueEntry *sentinel;
  void *allocation;
  ValueEntry *entries;

  bool find(const Key &key, ValueEntry *&result) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    if (entries) {
      ValueEntry *entry = entries + (static_cast<size_t>(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            return result != 0;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return false;
  }
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    PipboyValue *value = 0;
    ValueEntry *entry = 0;
    if (find(key, entry))
      value = entry->value;
    return static_cast<PipboyPrimitive<T> *>(value);
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    return members.get<T>(key);
  }
};
extern Key PipboyInventoryData_ValueKeySC, PipboyInventoryData_DifferenceKeySC, PipboyInventoryData_DiffRatingKeySC;
extern unsigned InventoryUserUIUtils_GetNumDamagePositions();
extern PipboyObject *GetItemCardDamageEntry_PipboyObject_u_int(PipboyObject *, unsigned);
extern int PipboyInventoryUtils_GetComparisonDiff(float, float);

void SetResistComparisonDifference_PipboyObject_PipboyObject(PipboyObject *current, PipboyObject *comparison) {
  for (unsigned i = 0; i < InventoryUserUIUtils_GetNumDamagePositions(); ++i) {
    PipboyObject *a = GetItemCardDamageEntry_PipboyObject_u_int(current, i + 1);
    if (a) {
      float value = a->get<float>(PipboyInventoryData_ValueKeySC)->value;
      PipboyObject *b = GetItemCardDamageEntry_PipboyObject_u_int(comparison, i + 1);
      float previous = b ? b->get<float>(PipboyInventoryData_ValueKeySC)->value : 0.0f;
      PipboyPrimitive<float> *difference = a->get<float>(PipboyInventoryData_DifferenceKeySC);
      PipboyPrimitive<int> *rating = a->get<int>(PipboyInventoryData_DiffRatingKeySC);
      if (difference && rating) {
        difference->set(difference->value - previous);
        rating->set(PipboyInventoryUtils_GetComparisonDiff(value, value - difference->value));
      }
    }
  }
}
}   // namespace ns_SetResistComparisonDifference

// @f4 0x140c17e10
namespace ns_SetComparisonDifference_int {
namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019 (BSFixedStringCS: one pool entry pointer)
class BSFixedStringCS
{
public:
    BSStringPool::Entry* pData;   // 00
};

typedef BSFixedStringCS BSFixedString;

// src: RTTI (PipboyValue)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();   // slot 5: marks the value changed for the next Pipboy update

    char unk08[0x18 - 0x08];
};

// src: RTTI (PipboyPrimitiveValue<T>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    void SetValue(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;   // 18
};

// src: RTTI (PipboyObject, reduced)
class PipboyObject : public PipboyValue
{
public:
};

PipboyPrimitiveValue<int>* PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(PipboyObject* apObject, const BSFixedString& aName);     // PipboyObject::GetPrimitiveMember<int>
PipboyPrimitiveValue<float>* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* apObject, const BSFixedString& aName);   // PipboyObject::GetPrimitiveMember<float>

namespace PipboyInventoryUtils
{
    enum COMPARISON_DIFF
    {
    };

    COMPARISON_DIFF GetComparisonDiff(float afItemValue, float afCompareValue);
}

// `anonymous namespace'::GetItemCardEntry
PipboyObject* GetItemCardEntry_PipboyObject_BSFixedStringCS(PipboyObject* apItemObj, const BSFixedStringCS& aValueID);

// static Pipboy member names: the value, its difference and the difference rating
extern const BSFixedString PipboyInventoryData_ValueKeySC;
extern const BSFixedString PipboyInventoryData_DifferenceKeySC;
extern const BSFixedString PipboyInventoryData_DiffRatingKeySC;

namespace
{
    template <class T>
    void SetComparisonDifference(const BSFixedStringCS& aValueID, PipboyObject* apItemObj, PipboyObject* apCompareObj);

    // src: PC_PDB_2019 0x140c17e10
    template <>
    void SetComparisonDifference<int>(const BSFixedStringCS& aValueID, PipboyObject* apItemObj, PipboyObject* apCompareObj)
    {
        PipboyObject* pItemEntry = GetItemCardEntry_PipboyObject_BSFixedStringCS(apItemObj, aValueID);
        if (pItemEntry)
        {
            PipboyObject* pCompareEntry = GetItemCardEntry_PipboyObject_BSFixedStringCS(apCompareObj, aValueID);
            float fItemValue = (float)PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(pItemEntry, PipboyInventoryData_ValueKeySC)->Value;
            float fCompareValue = pCompareEntry ? (float)PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(pCompareEntry, PipboyInventoryData_ValueKeySC)->Value : 0.0f;
            PipboyPrimitiveValue<float>* pDiff = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(pItemEntry, PipboyInventoryData_DifferenceKeySC);
            PipboyPrimitiveValue<int>* pDiffRating = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(pItemEntry, PipboyInventoryData_DiffRatingKeySC);
            if (pDiff && pDiffRating)
            {
                pDiff->SetValue(fItemValue - fCompareValue);
                pDiffRating->SetValue(PipboyInventoryUtils::GetComparisonDiff(fItemValue, fCompareValue));
            }
        }
    }
}
}   // namespace ns_SetComparisonDifference_int

// @f4 0x140c17f10
namespace ns_SetComparisonDifference_float {
extern void* GetItemCardEntry_PipboyObject_BSFixedStringCS(void* a, void* b);
extern void* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(void* a, void* b);
extern void* PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(void* a, void* b);
extern int PipboyInventoryUtils_GetComparisonDiff(float a, float b);

extern int PipboyInventoryData_ValueKeySC;
extern int PipboyInventoryData_DifferenceKeySC;
extern int PipboyInventoryData_DiffRatingKeySC;

struct VObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};

// SetComparisonDifference_float: 248 bytes. src: reasoned from disassembly.
void SetComparisonDifference_float(void* arg1, void* arg2, void* arg3) {
    void* p = GetItemCardEntry_PipboyObject_BSFixedStringCS(arg2, arg1);
    if (!p) {
        return;
    }

    void* q = GetItemCardEntry_PipboyObject_BSFixedStringCS(arg3, arg1);

    void* r = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p, &PipboyInventoryData_ValueKeySC);
    float xmm7 = *(float*)((char*)r + 0x18);

    float xmm6;
    if (q) {
        void* s = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(q, &PipboyInventoryData_ValueKeySC);
        xmm6 = *(float*)((char*)s + 0x18);
    } else {
        xmm6 = 0.0f;
    }

    void* u = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p, &PipboyInventoryData_DifferenceKeySC);
    void* w = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(p, &PipboyInventoryData_DiffRatingKeySC);

    if (!u) {
        return;
    }
    if (!w) {
        return;
    }

    float diff = xmm7 - xmm6;
    float* pu = (float*)((char*)u + 0x18);
    if (diff != *pu) {
        *pu = diff;
        reinterpret_cast<VObj*>(u)->v5();
    }

    int rv = PipboyInventoryUtils_GetComparisonDiff(xmm7, xmm6);
    int* pw = (int*)((char*)w + 0x18);
    if (*pw != rv) {
        *pw = rv;
        reinterpret_cast<VObj*>(w)->v5();
    }
}
}   // namespace ns_SetComparisonDifference_float

// @f4 0x140c18b50
namespace ns_PipboyPrimitiveValue_float_operator_assign {
class ScaledObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void OnChanged();

    ScaledObject* PipboyPrimitiveValue_float_operator_assign(float value);

    uint64_t unk08;
    uint64_t unk10;
    float value;
};

// Stores value and notifies when it changes.
ScaledObject* ScaledObject::PipboyPrimitiveValue_float_operator_assign(float newValue) {
    if (newValue != value) {
        value = newValue;
        OnChanged();
    }
    return this;
}
}   // namespace ns_PipboyPrimitiveValue_float_operator_assign

// @f4 0x140c1a9b0
namespace ns_ItemEntrySorter_ItemCardValueSorter {
// The original is a member of an anonymous-namespace sorter class, which cannot be spelled here, so the
// function keeps its address placeholder.

struct PipboyObject;
struct BSFixedStringCS { void* pData; };

struct PipboyIntValue { uint8_t pad[0x18]; int value; };
struct PipboyFloatValue { uint8_t pad[0x18]; float value; };
struct PipboyUIntValue { uint8_t pad[0x18]; uint32_t value; };

extern const uint8_t PipboyInventoryData_ValueTypeKeySC[];
extern const uint8_t PipboyInventoryData_ValueKeySC[];

PipboyObject* GetItemCardEntry_PipboyObject_BSFixedStringCS(PipboyObject* apObject, const BSFixedStringCS& arEntryName);
PipboyUIntValue* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* apObject, const uint8_t* key);
PipboyFloatValue* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* apObject, const uint8_t* key);
PipboyIntValue* PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(PipboyObject* apObject, const uint8_t* key);

template <class T>
static __forceinline int CompareNullable(T* a, T* b)
{
    int result = 0;
    if (a) {
        if (!b) result = -1;
    } else if (b) {
        result = 1;
    }
    return result;
}

int ItemEntrySorter_ItemCardValueSorter(void* self, PipboyObject* apP0, PipboyObject* apP1, const BSFixedStringCS& arEntryName)
{
    PipboyObject* p0 = GetItemCardEntry_PipboyObject_BSFixedStringCS(apP0, arEntryName);
    PipboyObject* p1 = GetItemCardEntry_PipboyObject_BSFixedStringCS(apP1, arEntryName);
    int result = CompareNullable(p0, p1);
    if (!p0 || !p1) return result;
    PipboyUIntValue* format = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(p0, PipboyInventoryData_ValueTypeKeySC);
    switch (format->value) {
    case 0: {
        PipboyIntValue* a = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(p0, PipboyInventoryData_ValueKeySC);
        PipboyIntValue* b = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(p1, PipboyInventoryData_ValueKeySC);
        result = CompareNullable(a, b);
        if (!a || !b) return result;
        if (a->value < b->value) result = 1;
        else if (a->value > b->value) result = -1;
        break;
    }
    case 2: {
        PipboyFloatValue* a = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p0, PipboyInventoryData_ValueKeySC);
        PipboyFloatValue* b = PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(p1, PipboyInventoryData_ValueKeySC);
        result = CompareNullable(a, b);
        if (!a || !b) return result;
        if (a->value < b->value) result = 1;
        else if (a->value > b->value) result = -1;
        break;
    }
    }
    return result;
}
}   // namespace ns_ItemEntrySorter_ItemCardValueSorter
