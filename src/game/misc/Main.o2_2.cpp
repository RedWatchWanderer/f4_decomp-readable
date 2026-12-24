// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x142aa1350
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Main {
extern float DEG_15_Main;
extern float fMaxAngleToConsiderForwardC_Main;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Main()
{
    fMaxAngleToConsiderForwardC_Main = DEG_15_Main;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Main

// @f4 0x142aa1370
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main {
extern float DEG_15_Main;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main = DEG_15_Main;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Main

// @f4 0x142aa1550
namespace ns_init_Movement_Constants_fSmallAngleS_Main {
extern float DEG_1_Main;
extern float fSmallAngleS_Main;

void init_Movement_Constants_fSmallAngleS_Main()
{
    fSmallAngleS_Main = DEG_1_Main;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Main

// @f4 0x142aa1570
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Main {
extern float DEG_1_Main;
extern float fSmallAngleSpeedS_Main;

void init_Movement_Constants_fSmallAngleSpeedS_Main()
{
    fSmallAngleSpeedS_Main = DEG_1_Main;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Main

// @f4 0x142aa1930
namespace ns_init_iFileLogging {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iFileLogging_2;   // INISetting "iFileLogging:MESSAGES"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iFileLogging();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iFileLogging:MESSAGES": registers it with the INISettingCollection.
// src: STRING "iFileLogging:MESSAGES" (the key of the setting at iFileLogging_2)
void InitINISetting_iFileLogging_MESSAGES()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iFileLogging_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iFileLogging);
}
}   // namespace ns_init_iFileLogging

// @f4 0x142aa1cf0
namespace ns_init_MainSinks_movementAvoidBoxManagerEventAdapter {
void atexit_MainSinks_movementAvoidBoxManagerEventAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_movementAvoidBoxManagerEventAdapter is statically initialised with the MovementAvoidBoxEventAdapter vtable)
// Registers the exit-time destructor of that MovementAvoidBoxEventAdapter object.
int RegisterExitDestructor_MovementAvoidBoxEventAdapter()
{
    return atexit_atonexit(atexit_MainSinks_movementAvoidBoxManagerEventAdapter);
}
}   // namespace ns_init_MainSinks_movementAvoidBoxManagerEventAdapter

// @f4 0x142aa1ee0
namespace ns_init_pPlayer {
void atexit_pPlayer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pPlayer()
{
    atexit_atonexit(atexit_pPlayer);
}
}   // namespace ns_init_pPlayer

// @f4 0x142aa2010
namespace ns_init_MainSinks_pathManagerPositionPlayerEventAdapter {
void atexit_MainSinks_pathManagerPositionPlayerEventAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_pathManagerPositionPlayerEventAdapter is statically initialised with the PathManagerPositionPlayerAdapter vtable)
// Registers the exit-time destructor of that PathManagerPositionPlayerAdapter object.
int RegisterExitDestructor_PathManagerPositionPlayerAdapter()
{
    return atexit_atonexit(atexit_MainSinks_pathManagerPositionPlayerEventAdapter);
}
}   // namespace ns_init_MainSinks_pathManagerPositionPlayerEventAdapter

// @f4 0x142aa20e0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_Main {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_Main;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_Main();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_Main()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_Main, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_Main

// @f4 0x142aa2110
namespace ns_init_sBasePathS {
struct Setting;

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Register(Setting* setting);
};

extern __declspec(thread) int32_t etMemContextS_2;
extern SettingCollection* SettingT_RegSettingCollection_pCollection;
extern Setting sBasePathS;

void SettingT_RegSettingCollection_InitCollection();
void atexit_sBasePathS();
int atexit_atonexit(void (*cleanup)());

int init_sBasePathS()
{
    int32_t* context = &etMemContextS_2;
    const int32_t previous = etMemContextS_2;
    *context = 0x63;
    SettingT_RegSettingCollection_InitCollection();
    SettingT_RegSettingCollection_pCollection->Register(&sBasePathS);
    *context = previous;
    return atexit_atonexit(atexit_sBasePathS);
}
}   // namespace ns_init_sBasePathS

// @f4 0x142aa2290
namespace ns_init_sCellResourceIndexFileList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sCellResourceIndexFileList_2;   // INISetting "sCellResourceIndexFileList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sCellResourceIndexFileList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sCellResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sCellResourceIndexFileList:Archive" (the key of the setting at sCellResourceIndexFileList_2)
void InitINISetting_sCellResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sCellResourceIndexFileList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sCellResourceIndexFileList);
}
}   // namespace ns_init_sCellResourceIndexFileList

// @f4 0x142aa24d0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_Main {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_Main[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_Main();

void init_BSScript_Constants_sEmptyStateNameC_Main()
{
    BSFixedString_ctor_char(sEmptyStateNameC_Main, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_Main

// @f4 0x142aa25c0
namespace ns_init_sGeometryPackageList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sGeometryPackageList_2;   // INISetting "sGeometryPackageList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sGeometryPackageList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sGeometryPackageList:Archive": registers it with the INISettingCollection.
// src: STRING "sGeometryPackageList:Archive" (the key of the setting at sGeometryPackageList_2)
void InitINISetting_sGeometryPackageList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sGeometryPackageList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sGeometryPackageList);
}
}   // namespace ns_init_sGeometryPackageList

// @f4 0x142aa2740
namespace ns_init_sResourceArchive2List {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchive2List_2;   // INISetting "sResourceArchive2List:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchive2List();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchive2List:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchive2List:Archive" (the key of the setting at sResourceArchive2List_2)
void InitINISetting_sResourceArchive2List_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchive2List_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceArchive2List);
}
}   // namespace ns_init_sResourceArchive2List

// @f4 0x142aa27a0
namespace ns_init_sResourceArchiveList2 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveList2_2;   // INISetting "sResourceArchiveList2:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveList2();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList2:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList2:Archive" (the key of the setting at sResourceArchiveList2_2)
void InitINISetting_sResourceArchiveList2_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveList2_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveList2);
}
}   // namespace ns_init_sResourceArchiveList2

// @f4 0x142aa2800
namespace ns_init_sResourceArchiveList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveList_2;   // INISetting "sResourceArchiveList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveList:Archive" (the key of the setting at sResourceArchiveList_2)
void InitINISetting_sResourceArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveList);
}
}   // namespace ns_init_sResourceArchiveList

// @f4 0x142aa2860
namespace ns_init_sResourceArchiveMemoryCacheList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveMemoryCacheList_2;   // INISetting "sResourceArchiveMemoryCacheList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveMemoryCacheList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveMemoryCacheList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveMemoryCacheList:Archive" (the key of the setting at sResourceArchiveMemoryCacheList_2)
void InitINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveMemoryCacheList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveMemoryCacheList);
}
}   // namespace ns_init_sResourceArchiveMemoryCacheList

// @f4 0x142aa28c0
namespace ns_init_sResourceArchiveRetainFileNameList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceArchiveRetainFileNameList_2;   // INISetting "sResourceArchiveRetainFileNameList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceArchiveRetainFileNameList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceArchiveRetainFileNameList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceArchiveRetainFileNameList:Archive" (the key of the setting at sResourceArchiveRetainFileNameList_2)
void InitINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceArchiveRetainFileNameList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceArchiveRetainFileNameList);
}
}   // namespace ns_init_sResourceArchiveRetainFileNameList

// @f4 0x142aa2920
namespace ns_init_sResourceDataDirsFinal {
struct Registration;
struct Registry
{
    virtual void Reset();
    virtual void Register(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS_2;
extern Registry* SettingT_INISettingCollection_pCollection;
extern Registration sResourceDataDirsFinal_2;

void SettingT_INISettingCollection_InitCollection();
void atexit_sResourceDataDirsFinal();
void atexit_atonexit(void (*cleanup)());

void init_sResourceDataDirsFinal()
{

    const int32_t previousContext = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&sResourceDataDirsFinal_2);
    etMemContextS_2 = previousContext;
    atexit_atonexit(atexit_sResourceDataDirsFinal);
}
}   // namespace ns_init_sResourceDataDirsFinal

// @f4 0x142aa2980
namespace ns_init_sResourceIndexFileList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceIndexFileList_2;   // INISetting "sResourceIndexFileList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceIndexFileList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceIndexFileList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceIndexFileList:Archive" (the key of the setting at sResourceIndexFileList_2)
void InitINISetting_sResourceIndexFileList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceIndexFileList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceIndexFileList);
}
}   // namespace ns_init_sResourceIndexFileList

// @f4 0x142aa29e0
namespace ns_init_sResourceStartUpArchiveList {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sResourceStartUpArchiveList_2;   // INISetting "sResourceStartUpArchiveList:Archive"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sResourceStartUpArchiveList();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sResourceStartUpArchiveList:Archive": registers it with the INISettingCollection.
// src: STRING "sResourceStartUpArchiveList:Archive" (the key of the setting at sResourceStartUpArchiveList_2)
void InitINISetting_sResourceStartUpArchiveList_Archive()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sResourceStartUpArchiveList_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_sResourceStartUpArchiveList);
}
}   // namespace ns_init_sResourceStartUpArchiveList

// @f4 0x142aa2a40
namespace ns_init_BSScript_Constants_sSelfVarNameC_Main {
class BSFixedString;

extern BSFixedString sSelfVarNameC_Main;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_Main();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_Main()
{
    BSFixedString_ctor_char(&sSelfVarNameC_Main, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_Main

// @f4 0x142aa2c50
namespace ns_init_BSScript_Constants_sStateVarNameC_Main {
class BSFixedString;

extern BSFixedString sStateVarNameC_Main;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_Main();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_Main()
{
    BSFixedString_ctor_char(&sStateVarNameC_Main, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_Main

// @f4 0x142aa30a0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Main {
struct FixedString
{
    const void* entry;
};

extern FixedString sUngroupedPropertyGroupNameC_Main;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main();

int init_BSScript_Constants_sUngroupedPropertyGroupNameC_Main()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_Main, "");
    return atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_Main

// @f4 0x142aa30d0
namespace ns_init_MainSinks_sleepWaitMovementAdapter {
void atexit_MainSinks_sleepWaitMovementAdapter();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MainSinks_sleepWaitMovementAdapter is statically initialised with the PlayerSleepWaitMovementControllerAdapter vtable)
// Registers the exit-time destructor of that PlayerSleepWaitMovementControllerAdapter object.
int RegisterExitDestructor_PlayerSleepWaitMovementControllerAdapter()
{
    return atexit_atonexit(atexit_MainSinks_sleepWaitMovementAdapter);
}
}   // namespace ns_init_MainSinks_sleepWaitMovementAdapter

// @f4 0x142aa30e0
namespace ns_init_spcameraPath {
void atexit_spcameraPath();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spcameraPath()
{
    atexit_atonexit(atexit_spcameraPath);
}
}   // namespace ns_init_spcameraPath

// @f4 0x142aa3330
namespace ns_init_bhkConvert_vBS2HkScaleSC_Main {
extern float fBS2HkScaleSC_Main;
extern float vBS2HkScaleSC_Main;
extern float vBS2HkScaleSC_m128_f32_1_Main;
extern float vBS2HkScaleSC_m128_f32_2_Main;

void init_bhkConvert_vBS2HkScaleSC_Main()
{
	vBS2HkScaleSC_Main = fBS2HkScaleSC_Main;
	vBS2HkScaleSC_m128_f32_1_Main = fBS2HkScaleSC_Main;
	vBS2HkScaleSC_m128_f32_2_Main = fBS2HkScaleSC_Main;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Main

// @f4 0x142aa3360
namespace ns_init_bhkConvert_vHk2BSScaleSC_Main {
extern float fHk2BSScaleSC_Main;
extern float vHk2BSScaleSC_Main;
extern float vHk2BSScaleSC_m128_f32_1_Main;
extern float vHk2BSScaleSC_m128_f32_2_Main;

void init_bhkConvert_vHk2BSScaleSC_Main()
{
	vHk2BSScaleSC_Main = fHk2BSScaleSC_Main;
	vHk2BSScaleSC_m128_f32_1_Main = fHk2BSScaleSC_Main;
	vHk2BSScaleSC_m128_f32_2_Main = fHk2BSScaleSC_Main;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Main

// @f4 0x142bd96b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Main

// @f4 0x142bd9710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main

// @f4 0x142bd9720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_2

// @f4 0x142bd9730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_3

// @f4 0x142bd9740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_4

// @f4 0x142bd9750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_5

// @f4 0x142bd9760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_6

// @f4 0x142bd9770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_7

// @f4 0x142bd9780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_8

// @f4 0x142bd9790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_9 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_9()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_9

// @f4 0x142bd97a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_10()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_10

// @f4 0x142bd97b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_11 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_11()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_11

// @f4 0x142bd97c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_12 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_12()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_12

// @f4 0x142bd97d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_13 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_13()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_13

// @f4 0x142bd97e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_14 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_14()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_14

// @f4 0x142bd97f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_15 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Main_15()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Main_15

// @f4 0x142bd9800
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_Main() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_Main

// @f4 0x142bd9810
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_Main_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_4;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_Main_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_4); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_Main_2

// @f4 0x142bd9820
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_Main_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_7;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_Main_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_7); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_Main_3

// @f4 0x142bd9830
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142bd9840
namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_Main

// @f4 0x142bd9850
namespace ns_atexit_BGSTypedItem_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main

// @f4 0x142bd9860
namespace ns_atexit_BGSTypedItem_TypeName_Main_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main_2() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main_2

// @f4 0x142bd9870
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142bd9880
namespace ns_atexit_BGSTypedItem_TypeName_Main_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main_3

// @f4 0x142bd9890
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142bd98a0
namespace ns_atexit_BGSTypedItem_TypeName_Main_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main_4

// @f4 0x142bd98b0
namespace ns_atexit_BGSTypedItem_TypeName_Main_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main_5

// @f4 0x142bd98c0
namespace ns_atexit_BGSTypedItem_TypeName_Main_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main_6

// @f4 0x142bd98d0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Main

// @f4 0x142bd98e0
namespace ns_atexit_BGSTypedItem_TypeName_Main_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_Main_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_Main_7

// @f4 0x142bd98f0
namespace ns_atexit_Main_sp3DMenuRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* Main_sp3DMenuRoot;

void atexit_Main_sp3DMenuRoot()
{
    RefObject* object = Main_sp3DMenuRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_sp3DMenuRoot

// @f4 0x142bd9910
namespace ns_atexit_Main_spFog {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* Main_spFog;

void atexit_Main_spFog()
{
    RefObject* object = Main_spFog;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spFog

// @f4 0x142bd9930
namespace ns_atexit_Main_spMenuRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* Main_spMenuRoot;

void atexit_Main_spMenuRoot()
{
    RefObject* object = Main_spMenuRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spMenuRoot

// @f4 0x142bd9950
namespace ns_atexit_Main_spSkyRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* Main_spSkyRoot;

void atexit_Main_spSkyRoot()
{
    RefObject* object = Main_spSkyRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spSkyRoot

// @f4 0x142bd9970
namespace ns_atexit_Main_spWeatherRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* Main_spWeatherRoot;

void atexit_Main_spWeatherRoot()
{
    RefObject* object = Main_spWeatherRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spWeatherRoot

// @f4 0x142bd9990
namespace ns_atexit_Main_spWorldRoot {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* Main_spWorldRoot;

void atexit_Main_spWorldRoot()
{
    RefObject* object = Main_spWorldRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Main_spWorldRoot

// @f4 0x142bd99b0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Main;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Main() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_Main); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Main

// @f4 0x142bd99c0
namespace ns_atexit_ComplexWatchRefsA {
struct WatchRefHandle
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long refCount;
};

struct WatchedReference
{
    unsigned char precedingBases[0x20];
    WatchRefHandle handleRef;
};

extern BSTArrayHeapAllocator ComplexWatchRefsA;
extern BSTArrayBase ComplexWatchRefsA_iSize;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x142bd99c0
void DestroyComplexWatchRefsA()
{
    WatchedReference** entry = static_cast<WatchedReference**>(ComplexWatchRefsA.data);
    if (entry != nullptr)
    {
        const uint32_t count = ComplexWatchRefsA_iSize.size;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                WatchedReference* reference = *entry;
                if (reference != nullptr)
                {
                    WatchRefHandle* handle = &reference->handleRef;
                    if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                        handle->DeleteThis();
                }
                ++entry;
            } while (--remaining != 0);
        }
        ComplexWatchRefsA.Deallocate();
        ComplexWatchRefsA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&ComplexWatchRefsA_iSize);
    BSTArrayHeapAllocator_dtor(&ComplexWatchRefsA);
}
}   // namespace ns_atexit_ComplexWatchRefsA

// @f4 0x142bd9a50
namespace ns_atexit_PositionPlayerJob_JList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PositionPlayerJob_JList;
void BSJobs_JobList_dtor(void *object);

void atexit_PositionPlayerJob_JList() { BSJobs_JobList_dtor(&PositionPlayerJob_JList); }
}   // namespace ns_atexit_PositionPlayerJob_JList

// @f4 0x142bda2e0
namespace ns_atexit_bPauseOnAltTab {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bPauseOnAltTab_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bPauseOnAltTab:General" (the key of the setting at bPauseOnAltTab_2)
void DestroyINISetting_bPauseOnAltTab_General()
{
	bPauseOnAltTab_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bPauseOnAltTab_2));
	Setting_dtor(&bPauseOnAltTab_2);
}
}   // namespace ns_atexit_bPauseOnAltTab

// @f4 0x142bda7a0
namespace ns_atexit_MainSinks_characterCollisionPlayerEventAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_PositionPlayerEvent_vftable;
extern void* MainSinks_characterCollisionPlayerEventAdapter;

void atexit_MainSinks_characterCollisionPlayerEventAdapter()
{
    MainSinks_characterCollisionPlayerEventAdapter = &BSTEventSink_PositionPlayerEvent_vftable;
}
}   // namespace ns_atexit_MainSinks_characterCollisionPlayerEventAdapter

// @f4 0x142bda7b0
namespace ns_atexit_Main_Swap_cullHA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cullHA;
void HighActorCuller_dtor(void *object);

void atexit_Main_Swap_cullHA() { HighActorCuller_dtor(&cullHA); }
}   // namespace ns_atexit_Main_Swap_cullHA

// @f4 0x142bda7c0
namespace ns_atexit_dataHandlerPostBuildFileListSource {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char dataHandlerPostBuildFileListSource[];
extern void* BSTSingletonExplicit_pInstanceS_2;
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor(void*);

void atexit_dataHandlerPostBuildFileListSource()
{
    BSTSingletonExplicit_pInstanceS_2 = 0;
    BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor(dataHandlerPostBuildFileListSource);
}
}   // namespace ns_atexit_dataHandlerPostBuildFileListSource

// @f4 0x142bda7e0
namespace ns_atexit_MainSinks_doorObstacleAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TESOpenCloseEvent_vftable;
extern void* MainSinks_doorObstacleAdapter;

void atexit_MainSinks_doorObstacleAdapter()
{
    MainSinks_doorObstacleAdapter = &BSTEventSink_TESOpenCloseEvent_vftable;
}
}   // namespace ns_atexit_MainSinks_doorObstacleAdapter

// @f4 0x142bda7f0
namespace ns_atexit_fAudioRumblePowerAttackAdj {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAudioRumblePowerAttackAdj_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAudioRumblePowerAttackAdj:audio" (the key of the setting at fAudioRumblePowerAttackAdj_2)
void DestroyINISetting_fAudioRumblePowerAttackAdj_audio()
{
	fAudioRumblePowerAttackAdj_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAudioRumblePowerAttackAdj_2));
	Setting_dtor(&fAudioRumblePowerAttackAdj_2);
}
}   // namespace ns_atexit_fAudioRumblePowerAttackAdj

// @f4 0x142bda870
namespace ns_atexit_fHavokTauRatio {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fHavokTauRatio".
extern SettingT<GameSettingCollection> fHavokTauRatio_2;

// Exit-time destructor of the game setting "fHavokTauRatio".  src: STRING "fHavokTauRatio" (the setting's key)
void DestroyGameSetting_fHavokTauRatio()
{
    fHavokTauRatio_2.~SettingT();
}
}   // namespace ns_atexit_fHavokTauRatio

// @f4 0x142bdabf0
namespace ns_atexit_fMaxActorVegetationCollisionDistance {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxActorVegetationCollisionDistance_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxActorVegetationCollisionDistance:General" (the key of the setting at fMaxActorVegetationCollisionDistance_2)
void DestroyINISetting_fMaxActorVegetationCollisionDistance_General()
{
	fMaxActorVegetationCollisionDistance_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxActorVegetationCollisionDistance_2));
	Setting_dtor(&fMaxActorVegetationCollisionDistance_2);
}
}   // namespace ns_atexit_fMaxActorVegetationCollisionDistance

// @f4 0x142bdaf70
namespace ns_atexit_iFileLogging {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iFileLogging:MESSAGES".
extern SettingT<INISettingCollection> iFileLogging_2;

// Exit-time destructor of the INI setting "iFileLogging:MESSAGES".  src: STRING "iFileLogging:MESSAGES" (the setting's key)
void DestroyINISetting_iFileLogging_MESSAGES()
{
    iFileLogging_2.~SettingT();
}
}   // namespace ns_atexit_iFileLogging

// @f4 0x142bdb1f0
namespace ns_atexit_BSTSingletonImplicit_instance_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_StageEventSource_QInstance_instance;
void BSTEventSource_MainStatus_StageEvent_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_Main() { BSTEventSource_MainStatus_StageEvent_dtor(&BSTSingletonImplicit_StageEventSource_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_Main

// @f4 0x142bdb200
namespace ns_atexit_MainSinks_movementAvoidBoxManagerEventAdapter {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_PositionPlayerEvent_vftable;
extern void* MainSinks_movementAvoidBoxManagerEventAdapter;

void atexit_MainSinks_movementAvoidBoxManagerEventAdapter()
{
    MainSinks_movementAvoidBoxManagerEventAdapter = &BSTEventSink_PositionPlayerEvent_vftable;
}
}   // namespace ns_atexit_MainSinks_movementAvoidBoxManagerEventAdapter

// @f4 0x142bdb350
namespace ns_atexit_pPlayer {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class PlayerCharacter : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<PlayerCharacter> pPlayer;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_pPlayer()
{
    pPlayer.~NiPointer<PlayerCharacter>();
}
}   // namespace ns_atexit_pPlayer

// @f4 0x142bdb440
namespace ns_atexit_MainSinks_pathManagerPositionPlayerEventAdapter {
struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PathManagerPositionPlayerAdapter :
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>
{
};
extern PathManagerPositionPlayerAdapter MainSinks_pathManagerPositionPlayerEventAdapter;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void atexit_MainSinks_pathManagerPositionPlayerEventAdapter()
{
    MainSinks_pathManagerPositionPlayerEventAdapter.PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
}
}   // namespace ns_atexit_MainSinks_pathManagerPositionPlayerEventAdapter

// @f4 0x142bdb510
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_Main() { BSFixedString_dtor(&sBaseObjectNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_Main

// @f4 0x142bdb520
namespace ns_atexit_sBasePathS {
class Setting;

// src: RTTI (RegSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class RegSettingCollection
{
public:
	virtual ~RegSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern RegSettingCollection* SettingT_RegSettingCollection_pCollection;
extern void* sBasePathS;
extern unsigned char SettingT_RegSettingCollection_vftable[];
void SettingT_RegSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sBasePath" (the key of the setting at sBasePathS)
void DestroyRegSetting_sBasePath()
{
	sBasePathS = SettingT_RegSettingCollection_vftable;
	SettingT_RegSettingCollection_InitCollection();
	SettingT_RegSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&sBasePathS));
	Setting_dtor(&sBasePathS);
}
}   // namespace ns_atexit_sBasePathS

// @f4 0x142bdb620
namespace ns_atexit_sCellResourceIndexFileList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sCellResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> sCellResourceIndexFileList_2;

// Exit-time destructor of the INI setting "sCellResourceIndexFileList:Archive".  src: STRING "sCellResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sCellResourceIndexFileList_Archive()
{
    sCellResourceIndexFileList_2.~SettingT();
}
}   // namespace ns_atexit_sCellResourceIndexFileList

// @f4 0x142bdb7a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_Main() { BSFixedString_dtor(&sEmptyStateNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_Main

// @f4 0x142bdb830
namespace ns_atexit_sGeometryPackageList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sGeometryPackageList:Archive".
extern SettingT<INISettingCollection> sGeometryPackageList_2;

// Exit-time destructor of the INI setting "sGeometryPackageList:Archive".  src: STRING "sGeometryPackageList:Archive" (the setting's key)
void DestroyINISetting_sGeometryPackageList_Archive()
{
    sGeometryPackageList_2.~SettingT();
}
}   // namespace ns_atexit_sGeometryPackageList

// @f4 0x142bdb930
namespace ns_atexit_sResourceArchive2List {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchive2List:Archive".
extern SettingT<INISettingCollection> sResourceArchive2List_2;

// Exit-time destructor of the INI setting "sResourceArchive2List:Archive".  src: STRING "sResourceArchive2List:Archive" (the setting's key)
void DestroyINISetting_sResourceArchive2List_Archive()
{
    sResourceArchive2List_2.~SettingT();
}
}   // namespace ns_atexit_sResourceArchive2List

// @f4 0x142bdb970
namespace ns_atexit_sResourceArchiveList2 {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList2:Archive".
extern SettingT<INISettingCollection> sResourceArchiveList2_2;

// Exit-time destructor of the INI setting "sResourceArchiveList2:Archive".  src: STRING "sResourceArchiveList2:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList2_Archive()
{
    sResourceArchiveList2_2.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveList2

// @f4 0x142bdb9b0
namespace ns_atexit_sResourceArchiveList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveList_2;

// Exit-time destructor of the INI setting "sResourceArchiveList:Archive".  src: STRING "sResourceArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveList_Archive()
{
    sResourceArchiveList_2.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveList

// @f4 0x142bdb9f0
namespace ns_atexit_sResourceArchiveMemoryCacheList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveMemoryCacheList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveMemoryCacheList_2;

// Exit-time destructor of the INI setting "sResourceArchiveMemoryCacheList:Archive".  src: STRING "sResourceArchiveMemoryCacheList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveMemoryCacheList_Archive()
{
    sResourceArchiveMemoryCacheList_2.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveMemoryCacheList

// @f4 0x142bdba30
namespace ns_atexit_sResourceArchiveRetainFileNameList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceArchiveRetainFileNameList:Archive".
extern SettingT<INISettingCollection> sResourceArchiveRetainFileNameList_2;

// Exit-time destructor of the INI setting "sResourceArchiveRetainFileNameList:Archive".  src: STRING "sResourceArchiveRetainFileNameList:Archive" (the setting's key)
void DestroyINISetting_sResourceArchiveRetainFileNameList_Archive()
{
    sResourceArchiveRetainFileNameList_2.~SettingT();
}
}   // namespace ns_atexit_sResourceArchiveRetainFileNameList

// @f4 0x142bdba70
namespace ns_atexit_sResourceDataDirsFinal {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceDataDirsFinal:Archive".
extern SettingT<INISettingCollection> sResourceDataDirsFinal_2;

// Exit-time destructor of the INI setting "sResourceDataDirsFinal:Archive".  src: STRING "sResourceDataDirsFinal:Archive" (the setting's key)
void DestroyINISetting_sResourceDataDirsFinal_Archive()
{
    sResourceDataDirsFinal_2.~SettingT();
}
}   // namespace ns_atexit_sResourceDataDirsFinal

// @f4 0x142bdbab0
namespace ns_atexit_sResourceIndexFileList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceIndexFileList:Archive".
extern SettingT<INISettingCollection> sResourceIndexFileList_2;

// Exit-time destructor of the INI setting "sResourceIndexFileList:Archive".  src: STRING "sResourceIndexFileList:Archive" (the setting's key)
void DestroyINISetting_sResourceIndexFileList_Archive()
{
    sResourceIndexFileList_2.~SettingT();
}
}   // namespace ns_atexit_sResourceIndexFileList

// @f4 0x142bdbaf0
namespace ns_atexit_sResourceStartUpArchiveList {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sResourceStartUpArchiveList:Archive".
extern SettingT<INISettingCollection> sResourceStartUpArchiveList_2;

// Exit-time destructor of the INI setting "sResourceStartUpArchiveList:Archive".  src: STRING "sResourceStartUpArchiveList:Archive" (the setting's key)
void DestroyINISetting_sResourceStartUpArchiveList_Archive()
{
    sResourceStartUpArchiveList_2.~SettingT();
}
}   // namespace ns_atexit_sResourceStartUpArchiveList

// @f4 0x142bdbb30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_Main() { BSFixedString_dtor(&sSelfVarNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_Main

// @f4 0x142bdbc80
namespace ns_atexit_BSScript_Constants_sStateVarNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_Main() { BSFixedString_dtor(&sStateVarNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_Main

// @f4 0x142bdbf50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_Main;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_Main); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_Main

// @f4 0x142bdbf60
namespace ns_atexit_MainSinks_sleepWaitMovementAdapter {
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
struct PositionPlayerEvent;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class PlayerSleepWaitMovementControllerAdapter :
    public BSTEventSink<TESSleepStartEvent>,
    public BSTEventSink<TESSleepStopEvent>,
    public BSTEventSink<TESWaitStartEvent>,
    public BSTEventSink<TESWaitStopEvent>,
    public BSTEventSink<PositionPlayerEvent>
{
};
extern PlayerSleepWaitMovementControllerAdapter MainSinks_sleepWaitMovementAdapter;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void atexit_MainSinks_sleepWaitMovementAdapter()
{
    MainSinks_sleepWaitMovementAdapter.PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
}
}   // namespace ns_atexit_MainSinks_sleepWaitMovementAdapter

// @f4 0x142bdbfb0
namespace ns_atexit_Main_RunCameraPath_spcameraOffsetRef {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spcameraOffsetRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_Main_RunCameraPath_spcameraOffsetRef()
{
    spcameraOffsetRef.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_Main_RunCameraPath_spcameraOffsetRef

// @f4 0x142bdbfe0
namespace ns_atexit_spcameraPath {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* spcameraPath;

void atexit_spcameraPath()
{
    RefObject* object = spcameraPath;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spcameraPath
