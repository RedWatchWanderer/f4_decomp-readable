// Functions of shared/nvflex/NVFlex in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1402690d0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_ProcessExplosionEvents {
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectCELL;
extern BSFixedString *BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern const char string_2[];
namespace BSRandom { int Int(int, int); }
template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() { return iterator(size == 0 ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(size == 0 ? 0 : static_cast<T *>(data) + size);
  }
};

namespace NVFlex {
inline void CopyPosition(NiPoint3 &dest, const NiPoint3 &source) {
    dest.x = source.x;
    dest.y = source.y;
    dest.z = source.z;
}
struct ExplosionEvent {
    TESObjectCELL *cell;
    const char *weaponName;
    NiPoint3 position;
    float radius, strength, bias, lifetime;
    ExplosionEvent &operator=(const ExplosionEvent &e) {
        cell = e.cell;
        weaponName = e.weaponName;
        CopyPosition(position, e.position);
        radius = e.radius;
        strength = e.strength;
        bias = e.bias;
        lifetime = e.lifetime;
        return *this;
    }
};
struct ExplosionTemplate {
    float strengthMin, strengthMax, bias, radius;
    char debrisProperties[8];
    int debrisCountMin, debrisCountMax;
};
struct DebrisTemplate;
class Simulation {
public:
    void addExplosion(const NiPoint3&, float, float, float, float, float);
    bool addRigid(TESObjectCELL*, const NiPoint3&, const NiPoint3&, const NiPoint3&, DebrisTemplate*);
};
ExplosionTemplate *GetExplosion(const char*);
DebrisTemplate *GetDebris(const char*, const BSFixedString&, const char*, float);
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *) throw();
  ~Timer() throw();
  const char *name;
  double enterTime;
  bool myTimerOff;
};

}

extern BSTArray<NVFlex::ExplosionEvent> NVFlex_explosionEvents;
extern NVFlex::Simulation **NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x1402690d0
void ProcessExplosionEvents() throw() {
    Timer<timer::CPU> t("NVFlex::ProcessExplosionEvents");
    Simulation *simulation = *NVFlex_sims;
    ExplosionEvent event;
    for (const auto &source : NVFlex_explosionEvents) {
        event = source;
        ExplosionTemplate *explosion = GetExplosion(event.weaponName);
        if (!explosion)
            return;
        simulation->addExplosion(event.position, event.radius * explosion->radius,
            event.strength * explosion->strengthMin, event.strength * explosion->strengthMax,
            event.bias * explosion->bias, event.lifetime);
        int count = BSRandom::Int(explosion->debrisCountMin, explosion->debrisCountMax);
        for (int i = 0; i < count; ++i) {
            BSFixedString material;
            DebrisTemplate *debris = GetDebris("Explosion", *BSFixedString_ctor_char(&material, string_2), string_2, 0.0f);
            BSFixedString_dtor(&material);
            if (debris)
                (*NVFlex_sims)->addRigid(event.cell, event.position, NiPoint3(0,0,0), NiPoint3(0,0,0), debris);
        }
    }
    if (NVFlex_explosionEvents.data)
        NVFlex_explosionEvents.size = 0;
}
}
}   // namespace ns_NVFlex_ProcessExplosionEvents
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
