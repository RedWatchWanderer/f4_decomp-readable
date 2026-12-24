// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3da10
namespace ns_init_fAvoidNodeCostSC {
// src: PC_PDB_2019 0x142b3da10: fAvoidNodeCostSC. One definition, two functions: its dynamic initializer 0x142b3da10 and its atexit
// destructor 0x142c036c0.
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);
}   // namespace ns_init_fAvoidNodeCostSC

// @f4 0x142b3daf0
namespace ns_init_fAvoidanceTimeDeltaSC {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fAvoidanceTimeDeltaSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fAvoidanceTimeDelta_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAvoidanceTimeDeltaSC()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fAvoidanceTimeDeltaSC);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fAvoidanceTimeDelta_Pathfinding);
}
}   // namespace ns_init_fAvoidanceTimeDeltaSC

// @f4 0x142b3db80
namespace ns_init_fMaxAvoidanceRadiusSC {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxAvoidanceRadiusSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fMaxAvoidanceRadius_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxAvoidanceRadiusSC()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxAvoidanceRadiusSC);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fMaxAvoidanceRadius_Pathfinding);
}
}   // namespace ns_init_fMaxAvoidanceRadiusSC

// @f4 0x142b3dbf0
namespace ns_init_fMaxDistanceMovedSC {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxDistanceMovedSC;

void SettingT_INISettingCollection_InitCollection();
void atexit_fMaxDistanceMovedSC();
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxDistanceMovedSC()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxDistanceMovedSC);
	etMemContextS_2 = saved;
	return atexit_atonexit(atexit_fMaxDistanceMovedSC);
}
}   // namespace ns_init_fMaxDistanceMovedSC

// @f4 0x142b3dc60
namespace ns_init_fMaxTimeBlockedByActorsSC {
extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
	~MemoryContextScope() { etMemContextS_2 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the singleton
extern unsigned char fMaxTimeBlockedByActorsSC[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fMaxTimeBlockedByActors:Pathfinding" (the key of the setting at fMaxTimeBlockedByActorsSC)
void InitINISetting_fMaxTimeBlockedByActors_Pathfinding()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fMaxTimeBlockedByActorsSC);
	}
	atexit_atonexit(DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding);
}
}   // namespace ns_init_fMaxTimeBlockedByActorsSC

// @f4 0x142b3dcd0
namespace ns_init_fMaxTimeSizeAvoidNodeSC {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxTimeSizeAvoidNodeSC();
extern "C" uint8_t fMaxTimeSizeAvoidNodeSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMaxTimeSizeAvoidNodeSC);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMaxTimeSizeAvoidNodeSC);
}
}   // namespace ns_init_fMaxTimeSizeAvoidNodeSC

// @f4 0x142b3dd40
namespace ns_init_fMinAvoidanceRadiusSC {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMinAvoidanceRadiusSC();
extern "C" uint8_t fMinAvoidanceRadiusSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMinAvoidanceRadiusSC);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fMinAvoidanceRadiusSC);
}
}   // namespace ns_init_fMinAvoidanceRadiusSC

// @f4 0x142b3ddb0
namespace ns_init_fMinDistanceMovedSC {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMinDistanceMovedSC;

void SettingT_INISettingCollection_InitCollection();
void atexit_fMinDistanceMovedSC();
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMinDistanceMovedSC()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMinDistanceMovedSC);
	etMemContextS_2 = saved;
	return atexit_atonexit(atexit_fMinDistanceMovedSC);
}
}   // namespace ns_init_fMinDistanceMovedSC
