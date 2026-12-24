// Functions of bsshader/BSFadeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4a510
namespace ns_init_BSFadeNode_fLODMultTrees {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSFadeNode_fLODMultTrees();
extern "C" uint8_t BSFadeNode_fLODMultTrees[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSFadeNode_fLODMultTrees);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_BSFadeNode_fLODMultTrees);
}
}   // namespace ns_init_BSFadeNode_fLODMultTrees

// @f4 0x142b4a680
namespace ns_init_fInteriorMeshLODLevel1FadeDefault {
// src: PC_PDB_2019 0x142b4a680: fInteriorMeshLODLevel1FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a680 and its atexit
// destructor 0x142c08650.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);
}   // namespace ns_init_fInteriorMeshLODLevel1FadeDefault

// @f4 0x142b4a6f0
namespace ns_init_fInteriorMeshLODLevel2FadeDefault {
// src: PC_PDB_2019 0x142b4a6f0: fInteriorMeshLODLevel2FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a6f0 and its atexit
// destructor 0x142c08690.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);
}   // namespace ns_init_fInteriorMeshLODLevel2FadeDefault

// @f4 0x142b4a790
namespace ns_init_fMeshLODFadeBoundDefault {
// src: PC_PDB_2019 0x142b4a790: fMeshLODFadeBoundDefault. One definition, two functions: its dynamic initializer 0x142b4a790 and its atexit
// destructor 0x142c086d0.
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);
}   // namespace ns_init_fMeshLODFadeBoundDefault

// @f4 0x142b4a800
namespace ns_init_fMeshLODFadePercentDefault {
// src: PC_PDB_2019 0x142b4a800: fMeshLODFadePercentDefault. One definition, two functions: its dynamic initializer 0x142b4a800 and its atexit
// destructor 0x142c08710.
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);
}   // namespace ns_init_fMeshLODFadePercentDefault

// @f4 0x142b4a870
namespace ns_init_fMeshLODFadeScalar {
// src: PC_PDB_2019 0x142b4a870: fMeshLODFadeScalar. One definition, two functions: its dynamic initializer 0x142b4a870 and its atexit
// destructor 0x142c08750.
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);
}   // namespace ns_init_fMeshLODFadeScalar

// @f4 0x142b4a8e0
namespace ns_init_fMeshLODFadeTimeDefault {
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
extern unsigned char fMeshLODFadeTimeDefault_2[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void atexit_fMeshLODFadeTimeDefault();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fMeshLODFadeTime:Display" (the key of the setting at fMeshLODFadeTimeDefault_2)
void InitINISetting_fMeshLODFadeTime_Display()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fMeshLODFadeTimeDefault_2);
	}
	atexit_atonexit(atexit_fMeshLODFadeTimeDefault);
}
}   // namespace ns_init_fMeshLODFadeTimeDefault

// @f4 0x142b4a950
namespace ns_init_fMeshLODLevel1FadeDist {
// src: PC_PDB_2019 0x142b4a950: fMeshLODLevel1FadeDist. One definition, two functions: its dynamic initializer 0x142b4a950 and its atexit
// destructor 0x142c087d0.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);
}   // namespace ns_init_fMeshLODLevel1FadeDist

// @f4 0x142b4a9c0
namespace ns_init_fMeshLODLevel1FadeTreeDefault {
// src: PC_PDB_2019 0x142b4a9c0: fMeshLODLevel1FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4a9c0 and its atexit
// destructor 0x142c08810.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);
}   // namespace ns_init_fMeshLODLevel1FadeTreeDefault

// @f4 0x142b4aa30
namespace ns_init_fMeshLODLevel2FadeDist {
// src: PC_PDB_2019 0x142b4aa30: fMeshLODLevel2FadeDist. One definition, two functions: its dynamic initializer 0x142b4aa30 and its atexit
// destructor 0x142c08850.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);
}   // namespace ns_init_fMeshLODLevel2FadeDist

// @f4 0x142b4aaa0
namespace ns_init_fMeshLODLevel2FadeTreeDefault {
// src: PC_PDB_2019 0x142b4aaa0: fMeshLODLevel2FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4aaa0 and its atexit
// destructor 0x142c08890.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);
}   // namespace ns_init_fMeshLODLevel2FadeTreeDefault

// @f4 0x142b4ab10
namespace ns_init_fSkyCellRefFadeDistance {
// src: PC_PDB_2019 0x142b4ab10: fSkyCellRefFadeDistance. One definition, two functions: its dynamic initializer 0x142b4ab10 and its atexit
// destructor 0x142c088d0.
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
}   // namespace ns_init_fSkyCellRefFadeDistance
