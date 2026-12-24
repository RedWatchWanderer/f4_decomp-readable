// Functions of shared/misc/JetpackUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1401d50d0
namespace ns_SettingT_GameSettingCollection_ctor_char_bool {
extern __declspec(thread) uint32_t etMemContextS_2;

class Setting;

void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void AddSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

class Setting {
public:
    virtual ~Setting();

    union {
        bool b;
        uint32_t u;
        float f;
    } value;
    const char* name;
};

struct ContextScope {
    ContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

template <class T>
class SettingT : public Setting {
public:
    SettingT(const char* settingName, bool initial);
    virtual ~SettingT();
};

// src: RTTI vtable SettingT<GameSettingCollection>; bool setting constructor that registers itself
template <>
SettingT<GameSettingCollection>::SettingT(const char* settingName, bool initial)
{
    name = settingName;
    value.u = 0;
    value.b = initial;
    ContextScope context(0x63);
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->AddSetting(this);
}
}   // namespace ns_SettingT_GameSettingCollection_ctor_char_bool

// @f4 0x1429b24c0
namespace ns_init_bJetpackInitialThrustOnlyOnTakeoff {
// src: PC_PDB_2019 0x1429b24c0: bJetpackInitialThrustOnlyOnTakeoff. One definition, two functions: its dynamic initializer 0x1429b24c0 and its atexit
// destructor 0x142b5aae0.
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
}   // namespace ns_init_bJetpackInitialThrustOnlyOnTakeoff

// @f4 0x142b5aae0
namespace ns_atexit_bJetpackInitialThrustOnlyOnTakeoff {
// src: PC_PDB_2019 0x1429b24c0: bJetpackInitialThrustOnlyOnTakeoff. One definition, two functions: its dynamic initializer 0x1429b24c0 and its atexit
// destructor 0x142b5aae0.
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
}   // namespace ns_atexit_bJetpackInitialThrustOnlyOnTakeoff

// @f4 0x142b5ab20
namespace ns_atexit_fJetpackDrainIntial {
// src: PC_PDB_2019 0x1429b2520: fJetpackDrainIntial. One definition, two functions: its dynamic initializer 0x1429b2520 and its atexit
// destructor 0x142b5ab20.
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
}   // namespace ns_atexit_fJetpackDrainIntial

// @f4 0x142b5ab60
namespace ns_atexit_fJetpackDrainSustained {
// src: PC_PDB_2019 0x1429b2590: fJetpackDrainSustained. One definition, two functions: its dynamic initializer 0x1429b2590 and its atexit
// destructor 0x142b5ab60.
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
}   // namespace ns_atexit_fJetpackDrainSustained

// @f4 0x142b5aba0
namespace ns_atexit_fJetpackMinFuelRequired {
// src: PC_PDB_2019 0x1429b2600: fJetpackMinFuelRequired. One definition, two functions: its dynamic initializer 0x1429b2600 and its atexit
// destructor 0x142b5aba0.
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
}   // namespace ns_atexit_fJetpackMinFuelRequired

// @f4 0x142b5abe0
namespace ns_atexit_fJetpackThrustInital {
// src: PC_PDB_2019 0x1429b2670: fJetpackThrustInital. One definition, two functions: its dynamic initializer 0x1429b2670 and its atexit
// destructor 0x142b5abe0.
SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
}   // namespace ns_atexit_fJetpackThrustInital

// @f4 0x142b5ac20
namespace ns_atexit_fJetpackThrustSustained {
// src: PC_PDB_2019 0x1429b26e0: fJetpackThrustSustained. One definition, two functions: its dynamic initializer 0x1429b26e0 and its atexit
// destructor 0x142b5ac20.
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
}   // namespace ns_atexit_fJetpackThrustSustained

// @f4 0x142b5ac60
namespace ns_atexit_fJetpackTimeToSustained {
// src: PC_PDB_2019 0x1429b2750: fJetpackTimeToSustained. One definition, two functions: its dynamic initializer 0x1429b2750 and its atexit
// destructor 0x142b5ac60.
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
}   // namespace ns_atexit_fJetpackTimeToSustained
