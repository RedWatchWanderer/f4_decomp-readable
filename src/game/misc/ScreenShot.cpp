// Functions of game/misc/ScreenShot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d56710
namespace ns_ScreenShot_TakeScreenShot {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace BSGraphics {
enum TextureFileFormat : int;
class RenderTargetManager {
public:
    void SaveRenderTargetToFile(int aiTarget, const char* apFilename, TextureFileFormat aeFormat, bool abMips);
};
}
void BSGraphics_RenderTargetManager_CopyRenderTargetToClipboard(BSGraphics::RenderTargetManager* apManager, unsigned int auiTarget);   // GenerateMipsForRenderTarget

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;   // BSGraphics::RenderTargetManager singleton

extern bool ScreenShot_bScreenshotToFile_uValue_str;          // INI: screenshots enabled
extern const char* ScreenShot_siniBaseName_uValue_str;   // INI: screenshot base name
extern int ScreenShot_iiniIndex_uValue_str;           // INI: screenshot index
extern bool ScreenShot_bScreenshotToClipboard_uValue_str;          // INI: copy screenshot to clipboard

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

// SettingCollection::WriteSettingsToFile() (0x140d56b20), inlined here.
struct INIPrefWriter : INIPrefSettingCollection
{
    bool WriteToFile()
    {
        bool bResult = false;
        if (pSettingFile && Open(true)) {
            bResult = WriteSettings();
            Close();
        }
        return bResult;
    }
};

namespace ScreenShot {

// src: PC_PDB_2019 0x140d56710
void TakeScreenShot(const char* apFilename, unsigned int aeFormat, unsigned int auiRenderTarget)
{
    if (ScreenShot_bScreenshotToFile_uValue_str || apFilename) {
        char filename[260];
        if (apFilename)
            strcpy_s(filename, 260, apFilename);
        else if (aeFormat == 2)
            BSsprintf(filename, 260, "%s%d.tga", ScreenShot_siniBaseName_uValue_str, ScreenShot_iiniIndex_uValue_str);
        else
            BSsprintf(filename, 260, "%s%d.png", ScreenShot_siniBaseName_uValue_str, ScreenShot_iiniIndex_uValue_str);
        BSGraphics_gRenderTargetManager.SaveRenderTargetToFile(auiRenderTarget, filename, (BSGraphics::TextureFileFormat)aeFormat, false);
        if (!apFilename) {
            char message2[260];
            BSsprintf(message2, 260, "ScreenShot: File '%s' created.", filename);
            SendHUDMessage::ShowHUDMessage(message2, 0, true, true);
            ++ScreenShot_iiniIndex_uValue_str;
            static_cast<INIPrefWriter*>(INIPrefAccess::Get())->WriteToFile();
        }
    }
    if (ScreenShot_bScreenshotToClipboard_uValue_str && !apFilename) {
        BSGraphics_RenderTargetManager_CopyRenderTargetToClipboard(&BSGraphics_gRenderTargetManager, auiRenderTarget);
        SendHUDMessage::ShowHUDMessage("Screenshot copied to clipboard.", 0, true, true);
    }
}

}
}   // namespace ns_ScreenShot_TakeScreenShot

// @f4 0x140d56870
namespace ns_ScreenShot_BufferScreenShot {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x2c];
    void* m38; // +0x38
};


extern unsigned char BSGraphics_gRenderTargetManager[];
extern unsigned char BSGraphics_gRenderer[];
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_CreateEmpty(void*, int, int);
void* BSGraphics_Renderer_Lock(void*);
void* BSGraphics_Renderer_Unlock(void*);
void* BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(void*, int, int, int, int);
void* BSGraphics_RenderTargetManager_AcquireRenderTarget(void*, int, int, int);
void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void*, int);
void* ImageSpaceManager_Gamma(int, int, unsigned char);

void ScreenShot_BufferScreenShot(Object* apArg1, int apArg2, int apArg3, int apArg4)
{
    BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics_gRenderTargetManager, apArg3, apArg3, apArg4);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    ImageSpaceManager_Gamma(apArg2, apArg3, 1);
    {
        unsigned char tmp[16];
        void* result4 = BSFixedString_ctor_char(tmp, "BufferedScreenshot");
        Object2* result5 = (Object2*)(NiTexture_CreateEmpty(result4, 0, 0));
        if ((void*)apArg1->m0 != (void*)result5)
        {
            Object3* value7 = apArg1->m0;
            if (result5 != 0)
            {
                void* value6 = apArg1->m0;
                _InterlockedIncrement((long*)&result5->m8);
                value7 = (Object3*)value6;
            }
            apArg1->m0 = (Object3*)result5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m8);
                if (count0 == 0)
                {
                    value7->vf1();
                }
            }
        }
        BSFixedString_dtor(tmp);
    }
    Object3* value10 = apArg1->m0;
    void* result8 = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(BSGraphics_gRenderTargetManager, apArg3, 0, 0, apArg4);
    value10->m38 = result8;
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSGraphics_gRenderTargetManager, apArg3);
}
}   // namespace ns_ScreenShot_BufferScreenShot

// @f4 0x140d56960
namespace ns_ScreenShot_SaveScreenShot {
void BSGraphics_Renderer_Lock(char*);
void BSGraphics_Renderer_MapTexture(char*, char*, uint32_t, void*);
void BGSSaveLoadFile_Write(char*, char*, uint32_t);
void BSGraphics_Renderer_UnmapTexture(char*, char*);
void BSGraphics_Renderer_Unlock(char*);
extern char BSGraphics_gRenderer[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScreenShot_SaveScreenShot(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        uint32_t unused8;
        uint32_t fC;
    };
    Local20 out1;
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x38));
    BSGraphics_Renderer_MapTexture(BSGraphics_gRenderer, value3, 1, &out1);
    uint32_t value5 = out1.fC;
    char* value6 = out1.f0;
    BGSSaveLoadFile_Write(arg0, value6, value5);
    char* value8 = *reinterpret_cast<char**>(arg1);
    char* value9 = *reinterpret_cast<char**>((value8 + 0x38));
    BSGraphics_Renderer_UnmapTexture(BSGraphics_gRenderer, value9);
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    char* value12 = *reinterpret_cast<char**>(arg1);
    if (value12 != 0) {
        long value13 = _InterlockedDecrement(reinterpret_cast<long*>((value12 + 0x8)));
        if (value13 == 0) {
            char* value14 = *reinterpret_cast<char**>(value12);
            (*reinterpret_cast<void (***)(char*)>(value12))[1](value12);
        }
    }
}
}   // namespace ns_ScreenShot_SaveScreenShot

// @f4 0x140d569f0
namespace ns_ScreenShot_GetScreenShotData {
typedef uint64_t code_t(...);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t BSGraphics_gRenderer;
extern int (__stdcall *imp_memcpy_s)(void*, uint64_t, const void*, uint64_t);

void ScreenShot_BufferScreenShot(int64_t *a1, uint32_t a2, uint32_t a3, uint32_t a4);
void* MemoryManager_Allocate(uint64_t, uint64_t, int, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSGraphics_Renderer_Lock(uint64_t);
void BSGraphics_Renderer_Unlock(uint64_t);
bool BSGraphics_Renderer_MapTexture(uint64_t a1, int64_t a2, uint32_t a3, int64_t a4);
void BSGraphics_Renderer_UnmapTexture(uint64_t a1, int64_t a2);

void * ScreenShot_GetScreenShotData(uint32_t auiSourceRenderTarget, uint32_t auiDestinationRenderTarget, uint32_t & arWidth, uint32_t & arHeight)
{
    int64_t *pl1;
    int64_t *ptextureScreenshot;
    uint64_t _DstSize;
    void * __restrict _Dst;
    struct { void * m0; uint32_t m8; unsigned int mc; } textureAccess;

    ptextureScreenshot = (int64_t *)0x0;
    ScreenShot_BufferScreenShot((int64_t *)(&ptextureScreenshot), auiSourceRenderTarget, auiDestinationRenderTarget, 3);
    pl1 = ptextureScreenshot;
    if (ptextureScreenshot != (int64_t *)0x0) {
        BSGraphics_Renderer_Lock((uint64_t)(&BSGraphics_gRenderer));
        BSGraphics_Renderer_MapTexture((uint64_t)(&BSGraphics_gRenderer), pl1[7], 1, (int64_t)(&textureAccess));
        arWidth = (textureAccess.m8) >> 2;
        arHeight = (textureAccess.mc) / (textureAccess.m8);
        _DstSize = (uint64_t)(textureAccess.mc);
        if (2 != MemoryManager_Instance_uiinitFence) {
            MemoryManager_UpdateInitState((uint64_t)(&MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
        }
        _Dst = (void *)MemoryManager_Allocate((uint64_t)(&MemoryManager_Instance_cbuffer), (uint64_t)(_DstSize), (int)(0), (int)(0));
        auto t1 = textureAccess.m0;
        imp_memcpy_s(_Dst, _DstSize, t1, _DstSize);
        BSGraphics_Renderer_UnmapTexture((uint64_t)(&BSGraphics_gRenderer), *(pl1 + 7));
        BSGraphics_Renderer_Unlock((uint64_t)(&BSGraphics_gRenderer));
        pl1 = pl1 + 0x1;
        long callRes1 = _InterlockedDecrement((long *)pl1);
        if (callRes1 == 0) {
            (**(code_t **)(*ptextureScreenshot + 8))(ptextureScreenshot);
        }
        return _Dst;
    }
    arWidth = 0;
    arHeight = 0;
    return (void *)0x0;
}
}   // namespace ns_ScreenShot_GetScreenShotData

// @f4 0x142aa3980
namespace ns_init_ScreenShot_bScreenshotToClipboard {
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
extern Setting ScreenShot_bScreenshotToClipboard;   // INISetting "bScreenshotToClipboard:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_ScreenShot_bScreenshotToClipboard();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bScreenshotToClipboard:Display": registers it with the INISettingCollection.
// src: STRING "bScreenshotToClipboard:Display" (the key of the setting at ScreenShot_bScreenshotToClipboard)
void InitINISetting_bScreenshotToClipboard_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&ScreenShot_bScreenshotToClipboard);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_ScreenShot_bScreenshotToClipboard);
}
}   // namespace ns_init_ScreenShot_bScreenshotToClipboard

// @f4 0x142aa39e0
namespace ns_init_ScreenShot_bScreenshotToFile {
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
extern Setting ScreenShot_bScreenshotToFile;   // INISetting "bScreenshotToFile:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_ScreenShot_bScreenshotToFile();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bScreenshotToFile:Display": registers it with the INISettingCollection.
// src: STRING "bScreenshotToFile:Display" (the key of the setting at ScreenShot_bScreenshotToFile)
void InitINISetting_bScreenshotToFile_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&ScreenShot_bScreenshotToFile);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_ScreenShot_bScreenshotToFile);
}
}   // namespace ns_init_ScreenShot_bScreenshotToFile

// @f4 0x142aa3a40
namespace ns_init_ScreenShot_iiniIndex {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting ScreenShot_iiniIndex;   // INIPrefSetting "iScreenShotIndex:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_ScreenShot_iiniIndex();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iScreenShotIndex:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iScreenShotIndex:Display" (the key of the setting at ScreenShot_iiniIndex)
void InitINIPrefSetting_iScreenShotIndex_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&ScreenShot_iiniIndex);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_ScreenShot_iiniIndex);
}
}   // namespace ns_init_ScreenShot_iiniIndex

// @f4 0x142aa3aa0
namespace ns_init_ScreenShot_siniBaseName {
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
extern Setting ScreenShot_siniBaseName;   // INISetting "sScreenShotBaseName:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_ScreenShot_siniBaseName();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sScreenShotBaseName:Display": registers it with the INISettingCollection.
// src: STRING "sScreenShotBaseName:Display" (the key of the setting at ScreenShot_siniBaseName)
void InitINISetting_sScreenShotBaseName_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&ScreenShot_siniBaseName);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_ScreenShot_siniBaseName);
}
}   // namespace ns_init_ScreenShot_siniBaseName

// @f4 0x142bdc500
namespace ns_atexit_ScreenShot_bScreenshotToClipboard {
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

// The INI setting "bScreenshotToClipboard:Display".
extern SettingT<INISettingCollection> ScreenShot_bScreenshotToClipboard;

// Exit-time destructor of the INI setting "bScreenshotToClipboard:Display".  src: STRING "bScreenshotToClipboard:Display" (the setting's key)
void DestroyINISetting_bScreenshotToClipboard_Display()
{
    ScreenShot_bScreenshotToClipboard.~SettingT();
}
}   // namespace ns_atexit_ScreenShot_bScreenshotToClipboard

// @f4 0x142bdc540
namespace ns_atexit_ScreenShot_bScreenshotToFile {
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

// The INI setting "bScreenshotToFile:Display".
extern SettingT<INISettingCollection> ScreenShot_bScreenshotToFile;

// Exit-time destructor of the INI setting "bScreenshotToFile:Display".  src: STRING "bScreenshotToFile:Display" (the setting's key)
void DestroyINISetting_bScreenshotToFile_Display()
{
    ScreenShot_bScreenshotToFile.~SettingT();
}
}   // namespace ns_atexit_ScreenShot_bScreenshotToFile

// @f4 0x142bdc580
namespace ns_atexit_ScreenShot_iiniIndex {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* ScreenShot_iiniIndex;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iScreenShotIndex:Display" (the key of the setting at ScreenShot_iiniIndex)
void DestroyINIPrefSetting_iScreenShotIndex_Display()
{
	ScreenShot_iiniIndex = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&ScreenShot_iiniIndex));
	Setting_dtor(&ScreenShot_iiniIndex);
}
}   // namespace ns_atexit_ScreenShot_iiniIndex

// @f4 0x142bdc5c0
namespace ns_atexit_ScreenShot_siniBaseName {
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

// The INI setting "sScreenShotBaseName:Display".
extern SettingT<INISettingCollection> ScreenShot_siniBaseName;

// Exit-time destructor of the INI setting "sScreenShotBaseName:Display".  src: STRING "sScreenShotBaseName:Display" (the setting's key)
void DestroyINISetting_sScreenShotBaseName_Display()
{
    ScreenShot_siniBaseName.~SettingT();
}
}   // namespace ns_atexit_ScreenShot_siniBaseName
