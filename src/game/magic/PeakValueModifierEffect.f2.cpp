// Functions of game/magic/PeakValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "types/BGSKeyword.h"
#include "types/ActiveEffect.h"
#include "types/PeakValueModifierEffect.h"
#include "layout/BSTSmartPointer_ActiveEffect.h"

// @f4 0x140c79ea0  game/magic/PeakValueModifierEffect.cpp:115
namespace ns_PeakValueModifierEffect_FindListPosition {
class ActiveEffect;
class PeakValueModifierEffect;
struct EffectSlot {
  ActiveEffect *ptr;
  ActiveEffect *get() const { return ptr; }
  operator ActiveEffect *() const { return ptr; }
};
struct EffectSetting {
  char formAndData[0xd0];
  unsigned data_eArchetype;
};
extern EffectSetting *ActiveEffect_QEffectSetting(const ActiveEffect *);
extern BGSKeyword *EffectSetting_GetAssociatedKeyword(const EffectSetting *);
extern float ActiveEffect_GetMagnitude(const ActiveEffect *);
extern void ActiveEffect_UpdateEffect(ActiveEffect *, float);
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct EffectIterator {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const { return current != rhs.current; }
  EffectSlot &operator*() const { return *current; }
};
struct ActiveEffectList {
  EffectArray entries;
  unsigned char iterating;
  EffectIterator begin() const {
    EffectSlot *p;
    if (!entries.size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(entries.data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!entries.size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(entries.data) + entries.size;
    return EffectIterator(p);
  }
};
struct MagicTarget {
  struct Methods {
    void *lifecycle[7];
    ActiveEffectList *(*GetActiveEffectList)(MagicTarget *);
  } *methods;
};
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  long refCount;
  char controllerAndSpell[76];
  MagicTarget *pTarget;
  char sourceAndDuration[36];
  unsigned uiFlags;
  char conditions[16];
  bool hasFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class ActorValueInfo;
class ValueModifierEffect : public ActiveEffect {
public:
  ActorValueInfo* pWhichActorValue;
  float fLastAVDelta;
};
template <class T> struct EffectPointer {
  T *pPtr;
  template <class U> void assign(U *const &value) {
    if (value != pPtr) {
      T *old = pPtr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      pPtr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class PeakValueModifierEffect : public ValueModifierEffect {
public:
  EffectPointer<ActiveEffect> spNext;
  void FindListPosition();
};

struct PositionVisitor {
  PeakValueModifierEffect *&pinsertAfter;
  PeakValueModifierEffect *&poldHead;
  PeakValueModifierEffect *self;
  void consider(PeakValueModifierEffect *effect) const {
    float magnitude = fabsf(ActiveEffect_GetMagnitude(effect));
    if (magnitude > fabsf(ActiveEffect_GetMagnitude(self)) &&
        (!pinsertAfter || magnitude < fabsf(ActiveEffect_GetMagnitude(pinsertAfter))))
      pinsertAfter = effect;
    if (effect->hasFlag(10))
      poldHead = effect;
  }
  bool matches(PeakValueModifierEffect *effect) const {
    BGSKeyword *keyword = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(effect));
    return keyword && keyword == EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(self)) &&
           self->pWhichActorValue == effect->pWhichActorValue;
  }
  void operator()(const EffectSlot &entry) const {
    if (!entry)
      return;
    PeakValueModifierEffect *effect = ActiveEffect_QEffectSetting(entry)->data_eArchetype == 34
                                          ? static_cast<PeakValueModifierEffect *>(entry.get())
                                          : 0;
    if (!effect)
      return;
    if (!matches(effect))
      return;
    consider(effect);
  }
};

// src: PC_PDB_2019 0x140c79ea0
void PeakValueModifierEffect::FindListPosition() {
  if (!pTarget)
    return;
  PeakValueModifierEffect *pinsertAfter = 0;
  PeakValueModifierEffect *poldHead = 0;
  PositionVisitor visit = {pinsertAfter, poldHead, this};
  ActiveEffectList *list = pTarget->methods->GetActiveEffectList(pTarget);
  if (list) {
    unsigned char &depth = list->iterating;
    ++depth;
    EffectIterator start = list->begin();
    EffectIterator &it = start;
    const EffectIterator end = list->end();
    for (; it != end; ++it)
      visit(*it);
    --depth;
  }
  if (pinsertAfter) {
    ActiveEffect *next = pinsertAfter->spNext.pPtr;
    pinsertAfter->spNext.assign(this);
    spNext.assign(next);
  } else {
    uiFlags |= ::ActiveEffect::IS_PEAK_LIST_HEAD;
    if (poldHead) {
      poldHead->uiFlags &= ~::ActiveEffect::IS_PEAK_LIST_HEAD;
      ActiveEffect_UpdateEffect(poldHead, 0.0f);
      spNext.assign(poldHead);
    }
  }
}
}   // namespace ns_PeakValueModifierEffect_FindListPosition

// @f4 0x140c7a1f0  game/magic/PeakValueModifierEffect.cpp:124
namespace ns_PeakValueModifierEffect_lambda_6dce7675_operator_call {
struct lambda_6dce7675   // the members used here
{
    PeakValueModifierEffect* __this;   // 0x00
    PeakValueModifierEffect** pinsertAfter;   // 0x08
    PeakValueModifierEffect** poldHead;   // 0x10
};

void* ActiveEffect_QEffectSetting(void*);
float ActiveEffect_GetMagnitude(void*);
uint32_t PeakValueModifierEffect_IsPeakValueMatch(PeakValueModifierEffect* a1,int64_t a2);

static inline bool Cond_1(int64_t * a2)
{
    return (void *)*a2 == (void *)0x0;
  }
__forceinline uint8_t Cond_2(uint8_t c1)
{
    return c1 != '\0';
}

static inline bool Cond_3(int64_t * a2)
{
    return Cond_1(a2);
}

static inline char Cond_4(int bits)
{
    return (bits & 1) != 0;
}

static inline bool Cond_5(int64_t * a2)
{
    return Cond_3(a2);
}

static inline bool Cond_6(int64_t * a2)
{
    return Cond_5(a2);
}

uint64_t PeakValueModifierEffect_lambda_6dce7675_operator_call(lambda_6dce7675* self,layout::BSTSmartPointer_ActiveEffect* arspEffect)
{

  void * __restrict pv2;

  if (!(Cond_6(reinterpret_cast<int64_t*>(arspEffect)))) {
  pv2 = ActiveEffect_QEffectSetting((void *)arspEffect->pPtr);
  if (*(int *)((int64_t)pv2 + 0xd0) == 0x22) {
    pv2 = (void *)arspEffect->pPtr;
  }
  else {
    pv2 = (void *)0x0;
  }
  {

          uint8_t c1;

          c1 = (int8_t)(PeakValueModifierEffect_IsPeakValueMatch(self->__this,(uint64_t)(pv2)));

          if (Cond_2(c1)) {
            unsigned int bits;
            {
              float f3;
              {
                float f4;
    f3 = ActiveEffect_GetMagnitude(pv2);
    f4 = ActiveEffect_GetMagnitude((void *)self->__this);
    if ((fabsf(f3) > fabsf(f4)) && ((*(void **)self->pinsertAfter == (void *)0x0 || (f4 = ActiveEffect_GetMagnitude(*(void **)self->pinsertAfter), fabsf(f3) < fabsf(f4))))) {
      *(void **)self->pinsertAfter = pv2;
    }
    }
              bits = *(unsigned int *)((uint64_t)pv2 + 0x84);
    bits >>= 10;
    }
            if (Cond_4(bits)) {
      *(void **)self->poldHead = pv2;
    }
    return 1;
  }
        }
  return 1;
}
  else {
    return 1;
  }
}
}   // namespace ns_PeakValueModifierEffect_lambda_6dce7675_operator_call
