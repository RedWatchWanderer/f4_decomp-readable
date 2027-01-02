// Functions of shared/tesforms/gameplay/BGSSoundOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "shared/bscoremath.h"

// @f4 0x1404c0240  shared/tesforms/gameplay/BGSSoundOutput.cpp:313
namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_GetAttenCurve {
struct CurveKey {
  float time, value;
  void set(float t, float v) {
    time = t;
    value = v;
  }
};
struct BSTObjectArena_Page {
  CurveKey cBuffer[32];
  BSTObjectArena_Page *pNext;
};
struct BSTObjectArena;
extern BSTObjectArena_Page *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena *, unsigned long long);
struct KeyIterator {
  CurveKey *key;
  BSTObjectArena_Page *block;
  KeyIterator(CurveKey *k, BSTObjectArena_Page *b) : key(k), block(b) {}
  KeyIterator(const KeyIterator &it) : key(it.key), block(it.block) {}
  CurveKey *operator->() const { return key; }
};
extern CurveKey *BSTObjectArena_Reserve_BSISoundOutputModel(BSTObjectArena *);
struct BSTObjectArena {
  void *pScrapHeap;
  BSTObjectArena_Page *pHead, **ppTail, *pCurr, *pAvail;
  CurveKey *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

  BSTObjectArena_Page *acquireBlock() {
    BSTObjectArena_Page *block = pAvail;
    if (block)
      pAvail = block->pNext;
    else
      block = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(BSTObjectArena_Page));
    return block;
  }
  BSTObjectArena_Page *appendBlock() {
    BSTObjectArena_Page *block = acquireBlock();
    if (block) {
      block->pNext = 0;
      *ppTail = block;
      ppTail = &block->pNext;
      return block;
    }
    return 0;
  }
  CurveKey *reserveKey() {
    if (!pCurr || pCurrAddPos == pCurr->cBuffer + 32) {
      BSTObjectArena_Page *block = appendBlock();
      pCurr = block;
      pCurrAddPos = block ? block->cBuffer : 0;
      if (!pCurrHeadPos)
        pCurrHeadPos = pCurrAddPos;
    }
    ++Size;
    return pCurrAddPos++;
  }

  KeyIterator end() const {
    CurveKey *k = pCurrAddPos;
    if (pCurr && k >= pCurr->cBuffer + 32 && pCurr->pNext)
      k = pCurr->pNext->cBuffer;
    return KeyIterator(k, 0);
  }
  KeyIterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : KeyIterator(pHead ? pCurrHeadPos : 0, pHead);
  }
};
struct DynamicAttenuationCharacteristics {
  char header[8];
  float attackStart, attackEnd, releaseStart, releaseEnd;
  unsigned char attack[4], release[4];
};
extern float fAbsoluteMaxDistC;
void BGSSoundOutput_DynamicAttenuationCharacteristics_GetAttenCurve(const DynamicAttenuationCharacteristics &shape, BSTObjectArena &arAttenCurveA) {
  if (CurveKey *key = BSTObjectArena_Reserve_BSISoundOutputModel(&arAttenCurveA))
    key->set(0.0f, 1.0f);
  if (shape.attackEnd != 0.0f) {
    float ffadeInStartVolume = shape.attack[0] * 0.01f;
    arAttenCurveA.begin()->value = ffadeInStartVolume;
    float start = shape.attackStart;
    if (start != 0.0f) {
      if (CurveKey *key = BSTObjectArena_Reserve_BSISoundOutputModel(&arAttenCurveA))
        key->set(start, ffadeInStartVolume);
    }
    float step = (shape.attackEnd - shape.attackStart) * 0.25f;
    float time = shape.attackStart + step;
    const unsigned char *value = shape.attack + 1;
    for (int i = 0; i < 3; ++i, time += step) {
      float level = *value * 0.01f;
      if (CurveKey *key = BSTObjectArena_Reserve_BSISoundOutputModel(&arAttenCurveA))
        key->set(time, level);
      ++value;
    }
    float end = shape.attackEnd;
    if (CurveKey *key = BSTObjectArena_Reserve_BSISoundOutputModel(&arAttenCurveA))
      key->set(end, 1.0f);
  }
  float release = shape.releaseStart;
  if (release != shape.attackEnd) {
    if (CurveKey *key = BSTObjectArena_Reserve_BSISoundOutputModel(&arAttenCurveA))
      key->set(release, 1.0f);
  }
  float step = (shape.releaseEnd - shape.releaseStart) * 0.25f;
  float time = shape.releaseStart + step;
  const unsigned char *value = shape.release;
  for (int i = 0; i < 3; ++i, time += step) {
    float level = *value * 0.01f;
    if (CurveKey *key = arAttenCurveA.reserveKey())
      key->set(time, level);
    ++value;
  }
  float ffadeOutEndVolume = shape.release[3] * 0.01f;
  float end = shape.releaseEnd;
  if (CurveKey *key = arAttenCurveA.reserveKey())
    key->set(end, ffadeOutEndVolume);
  if (ffadeOutEndVolume > 0.0f && fAbsoluteMaxDistC > shape.releaseEnd) {
    float endTime = fAbsoluteMaxDistC;
    if (CurveKey *key = BSTObjectArena_Reserve_BSISoundOutputModel(&arAttenCurveA))
      key->set(endTime, ffadeOutEndVolume);
  }
}
}   // namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_GetAttenCurve

// @f4 0x1404c05d0  shared/tesforms/gameplay/BGSSoundOutput.cpp:382
namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_GetVolumeFromDistance {
struct CurveKey {
  float position, value;
};
struct BSTObjectArena_Page {
  CurveKey cBuffer[32];
  BSTObjectArena_Page *pNext;
};
struct KeyIterator {
  CurveKey *key;
  BSTObjectArena_Page *page;
  KeyIterator(CurveKey *value, BSTObjectArena_Page *owner) : key(value), page(owner) {}
  void operator++() {
    ++key;
    if (key >= page->cBuffer + 32) {
      page = page->pNext;
      if (page)
        key = page->cBuffer;
    }
  }
};
struct BSTObjectArena {
  void *pScrapHeap;
  BSTObjectArena_Page *pHead;
  BSTObjectArena_Page **ppTail;
  BSTObjectArena_Page *pCurr;
  void *pAvail;
  CurveKey *pCurrAddPos;
  CurveKey *pCurrHeadPos;
  unsigned Size;
  void BSTObjectArenaScrapAllocBase_ctor();
  void BSTObjectArena_dtor_BSISoundOutputModel();
  BSTObjectArena() {
    BSTObjectArenaScrapAllocBase_ctor();
    pHead = 0;
    ppTail = &pHead;
    pCurr = 0;
    pAvail = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    Size = 0;
  }
  KeyIterator end() const {
    CurveKey *last = pCurrAddPos;
    if (pCurr && last >= pCurr->cBuffer + 32 && pCurr->pNext)
      last = pCurr->pNext->cBuffer;
    return KeyIterator(last, 0);
  }
  KeyIterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : KeyIterator(pHead ? pCurrHeadPos : 0, pHead);
  }
};
struct DynamicAttenuationCharacteristics {
  virtual ~DynamicAttenuationCharacteristics();
  virtual void reset() = 0;
  virtual void fillKeys(BSTObjectArena &) const = 0;
  float Data_fFadeInStart, Data_fFadeInEnd, Data_fFadeOutStart, end;
  unsigned char levels[8];
  float BGSSoundOutput_DynamicAttenuationCharacteristics_GetVolumeFromDistance(float distance) const;
};
float DynamicAttenuationCharacteristics::BGSSoundOutput_DynamicAttenuationCharacteristics_GetVolumeFromDistance(float afDistance) const {
  float result = 0.00001f;
  if (Data_fFadeInEnd != 0.0f && afDistance <= Data_fFadeInStart)
    return levels[0] * 0.01f;
  if (afDistance >= end)
    return levels[7] * 0.01f;
  if (afDistance >= Data_fFadeInEnd && afDistance <= Data_fFadeOutStart)
    return 1.0f;
  BSTObjectArena attenCurve;
  fillKeys(attenCurve);
  bool found = false;
  KeyIterator current = attenCurve.begin();
  ++current;
  KeyIterator previous = attenCurve.begin();
  for (; !found && current.key != attenCurve.end().key; ++current, ++previous) {
    if (current.key->position >= afDistance) {
      float fraction = (afDistance - previous.key->position) /
                       (current.key->position - previous.key->position);
      result = fraction * (current.key->value - previous.key->value) +
               previous.key->value;
      found = true;
    }
  }
  attenCurve.BSTObjectArena_dtor_BSISoundOutputModel();
  return result;
}
}   // namespace ns_BGSSoundOutput_DynamicAttenuationCharacteristics_GetVolumeFromDistance

// @f4 0x1404c0ac0  shared/tesforms/gameplay/BGSSoundOutput.cpp:89

namespace {
struct BGSSoundOutput {
struct DynamicAttenuationCharacteristics {
struct DataType {
    float fFadeInStart;
    float fFadeInEnd;
    float fFadeOutStart;
    float fFadeOutEnd;
    uint8_t ucFadeInCurveA[4];
    uint8_t ucFadeOutCurveA[4];
};
};
};

// src: PC_PDB_2019 0x1404c0ac0
void SetupDoubleFade(BGSSoundOutput::DynamicAttenuationCharacteristics::DataType& arNewData, float afMin, float afMax,
                     unsigned char aucFadeIn, unsigned char aucFadeOut)
{
    float threshold = 2.0f;
    float value = afMax - afMin;
    value = BSMAX(value, threshold);
    value *= 0.5f;

    BGSSoundOutput::DynamicAttenuationCharacteristics::DataType* data = &arNewData;
    data->fFadeInStart = afMin;
    data->fFadeInEnd = value + afMin;
    data->fFadeOutStart = value + afMin;
    data->fFadeOutEnd = afMax;

    unsigned char fadeIn = aucFadeIn;
    unsigned char fadeOut = aucFadeOut;

    data->ucFadeInCurveA[0] = 0;
    data->ucFadeInCurveA[1] = static_cast<unsigned char>(fadeIn >> 1);
    data->ucFadeInCurveA[2] = fadeIn;
    data->ucFadeInCurveA[3] = static_cast<unsigned char>(fadeIn + static_cast<unsigned char>((100 - static_cast<int>(fadeIn)) / 2));

    data->ucFadeOutCurveA[0] = static_cast<unsigned char>(100 - static_cast<unsigned char>((100 - static_cast<int>(fadeOut)) / 2));
    data->ucFadeOutCurveA[1] = fadeOut;
    data->ucFadeOutCurveA[2] = static_cast<unsigned char>(fadeOut >> 1);
    data->ucFadeOutCurveA[3] = 0;
}
}

// @f4 0x1404c17e0  shared/tesforms/gameplay/BGSSoundOutput.h:159
uint8_t BGSSoundOutput_DynamicAttenuationCharacteristics_QUsesFadeInCurve(uint64_t self)
{
    const float fadeInEnd = *reinterpret_cast<const float*>(self + 0xc);
    if (_mm_cvtss_f32(_mm_setzero_ps()) != fadeInEnd) {
        return 1;
    } else {
        return 0;
    }
}
