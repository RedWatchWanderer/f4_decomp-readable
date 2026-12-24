// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141279ea0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerArmorGeometry_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString;
class NiAVObject;
class NiNode;
class TESImageSpaceModifier;
class GlobalCollection;
struct HUDModeInitParams;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T* m_pObject;
};

class BSIntrusiveRefCounted {
public:
  BSIntrusiveRefCounted() : uiRefCount(0) {}
  unsigned int uiRefCount;
};

extern class PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
template <class T, class Policy> class BSTSingletonSDM {
public:
  BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry = static_cast<T*>(this); }
  char cPadding;
};
class BSTSingletonSDMOpStaticBuffer;

class BGSDefaultObjectManager {
public:
  char data[0x6d0];
  TESImageSpaceModifier* pPipboyImageSpace;
};
template <class T> class BSTSingletonImplicit {
public:
  static T& QInstance();
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
  SimpleAnimationGraphManagerHolder();
public:
  virtual ~SimpleAnimationGraphManagerHolder();
  char data[0x10];
};

template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
template <class E> class BSTEventSource {
public:
  void RegisterSink(BSTEventSink<E>* apSink);
};
template <class E> class BSTValueEventSink;
class PipboyLightEvent;
class PlayerAmmoCountEvent;
class PlayerWeaponReloadEvent;
struct CurrentRadsDisplayMagnitude;
struct CurrentRadsPercentOfLethal;
struct CurrentRadiationSourceCount;
template <class E> struct BSTValueEventSinkSize { enum { value = 0x10 }; };
template <> struct BSTValueEventSinkSize<PlayerAmmoCountEvent> { enum { value = 0x18 }; };
template <> struct BSTValueEventSinkSize<CurrentRadsDisplayMagnitude> { enum { value = 0x18 }; };
template <> struct BSTValueEventSinkSize<CurrentRadsPercentOfLethal> { enum { value = 0x18 }; };
template <> struct BSTValueEventSinkSize<CurrentRadiationSourceCount> { enum { value = 0x18 }; };
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  BSTValueEventSink();
  char data[BSTValueEventSinkSize<E>::value];
};
namespace PreloadPowerArmor { struct Event; }
namespace ExitPowerArmor { struct Event; }

class HUDModes {
public:
  HUDModes(const HUDModeInitParams& arParams);
  char data[0x20];
};
namespace nsHUDModes {
const HUDModeInitParams& QPowerArmorGeometryModesA();
}
extern BSTEventSource<PreloadPowerArmor::Event>& PreloadPowerArmor_QEventSource();
extern BSTEventSource<ExitPowerArmor::Event>& ExitPowerArmor_QEventSource();

template <class T, class A> class BSTArray : public A, public BSTArrayBase {};

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder,
                           public BSIntrusiveRefCounted,
                           public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>,
                           public BSTEventSink<PreloadPowerArmor::Event>,
                           public BSTEventSink<ExitPowerArmor::Event> {
public:
  PowerArmorGeometry();
  virtual ~PowerArmorGeometry();

  BSTValueEventSink<PipboyLightEvent> PipboySpotLightEvent;
  BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;
  BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloaded;
  BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;
  BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;
  BSTValueEventSink<CurrentRadiationSourceCount> RadiationSourceCount;
  TESImageSpaceModifier* pPAPipboyEffect;
  NiPointer<NiNode> spPADashDials;
  NiPointer<NiNode> spPipboyPAGlass;
  NiAVObject* pPADashLightSpot;
  NiAVObject* pPADashLightScope;
  NiAVObject* pPADashLightAux;
  NiAVObject* pPADash;
  NiAVObject* pPlane;
  NiAVObject* pCompass;
  BSTArray<void*, BSTArrayHeapAllocator> Queued3D;
  HUDModes ValidHUDModes;
  float fRadiationSmoother;
  NiPointer<NiNode> spdbHUDRain;
  bool bHudRain;
  bool bPrevShouldBeVisible;
  bool bPowerArmorEmergencyLightOn;
  bool bQueueInit;
  bool bPrevIsFirstPerson;
  bool bAmmoDirty;
  bool bInitialized;
};

// src: PC_PDB_2019 0x141279ea0
PowerArmorGeometry::PowerArmorGeometry()
    : ValidHUDModes(nsHUDModes::QPowerArmorGeometryModesA()), fRadiationSmoother(0.0f), bHudRain(false),
      bPrevShouldBeVisible(false), bPowerArmorEmergencyLightOn(false), bQueueInit(false), bPrevIsFirstPerson(false),
      bAmmoDirty(false), bInitialized(true) {
  pPAPipboyEffect = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pPipboyImageSpace;
  PreloadPowerArmor_QEventSource().RegisterSink(static_cast<BSTEventSink<PreloadPowerArmor::Event>*>(this));
  ExitPowerArmor_QEventSource().RegisterSink(static_cast<BSTEventSink<ExitPowerArmor::Event>*>(this));
}
}   // namespace ns_PowerArmorGeometry_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
