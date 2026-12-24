// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a744f0
namespace ns_init_fPowerArmorLimbArmorBase {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbArmorBase();
extern "C" uint8_t fPowerArmorLimbArmorBase_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbArmorBase_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPowerArmorLimbArmorBase);
}
}   // namespace ns_init_fPowerArmorLimbArmorBase

// @f4 0x142a74560
namespace ns_init_fPowerArmorLimbArmorDmgReductionExp {
extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
	~MemoryContextScope() { etMemContextS_2 = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the singleton
extern unsigned char fPowerArmorLimbArmorDmgReductionExp_2[];         // the setting object
void SettingT_GameSettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the key of the setting at fPowerArmorLimbArmorDmgReductionExp_2)
void InitGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_GameSettingCollection_InitCollection();
		SettingT_GameSettingCollection_pCollection->Add(fPowerArmorLimbArmorDmgReductionExp_2);
	}
	atexit_atonexit(DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp);
}
}   // namespace ns_init_fPowerArmorLimbArmorDmgReductionExp

// @f4 0x142a745d0
namespace ns_init_fPowerArmorLimbArmorFactor {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbArmorFactor();
extern "C" uint8_t fPowerArmorLimbArmorFactor_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbArmorFactor_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPowerArmorLimbArmorFactor);
}
}   // namespace ns_init_fPowerArmorLimbArmorFactor

// @f4 0x142a74640
namespace ns_init_fPowerArmorLimbDamageBase {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbDamageBase();
extern "C" uint8_t fPowerArmorLimbDamageBase_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbDamageBase_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPowerArmorLimbDamageBase);
}
}   // namespace ns_init_fPowerArmorLimbDamageBase

// @f4 0x142a746b0
namespace ns_init_fPowerArmorLimbDamageFactor {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;
extern uint8_t fPowerArmorLimbDamageFactor_2;

void SettingT_GameSettingCollection_InitCollection();
void DestroyGameSetting_fPowerArmorLimbDamageFactor();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPowerArmorLimbDamageFactor()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_GameSettingCollection_InitCollection();
	SettingT_GameSettingCollection_pCollection->Register(&fPowerArmorLimbDamageFactor_2);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyGameSetting_fPowerArmorLimbDamageFactor);
}
}   // namespace ns_init_fPowerArmorLimbDamageFactor

// @f4 0x142a74720
namespace ns_init_fPowerArmorLimbMaxDamageReduction {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbMaxDamageReduction();
extern "C" uint8_t fPowerArmorLimbMaxDamageReduction_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbMaxDamageReduction_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPowerArmorLimbMaxDamageReduction);
}
}   // namespace ns_init_fPowerArmorLimbMaxDamageReduction

// @f4 0x142a74790
namespace ns_init_fPowerArmorLimbMinDamageReduction {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbMinDamageReduction();
extern "C" uint8_t fPowerArmorLimbMinDamageReduction_2[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbMinDamageReduction_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fPowerArmorLimbMinDamageReduction);
}
}   // namespace ns_init_fPowerArmorLimbMinDamageReduction
