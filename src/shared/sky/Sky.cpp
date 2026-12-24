// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <math.h>
#include <stdint.h>
#include <atomic>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x14064c340
namespace ns_Sky_ctor {
class SkyRefObject {
public:
  virtual ~SkyRefObject();
  virtual void DeleteThis();
  long count;
  long release() {
    long remaining = _InterlockedDecrement(&count);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
struct SkyRef {
  SkyRefObject *object;
  SkyRef() : object(0) {}
  void reset() throw() {
    SkyRefObject *p = object;
    if (p) {
      object = 0;
      p->release();
    }
  }
};
struct SkyColor {
  float red, green, blue;
  SkyColor() : red(0), green(0), blue(0) {}
};
struct SkyColorA {
  float r, g, b, a;
  SkyColorA() : r(0), g(0), b(0), a(0) {}
};
struct RoomHandle {
  RoomHandle &operator=(unsigned id) {
    value = id;
    return *this;
  }
  unsigned value;
  RoomHandle() : value(0) {}
};
class ReferenceEffectController {
public:
  virtual ~ReferenceEffectController();
};
class SkyEffectController : public ReferenceEffectController {
public:
  virtual ~SkyEffectController();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct SkyArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  SkyArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&elements);
  }
};
struct SkySoundList {
  void *sound;
  SkySoundList *next;
  SkySoundList() : sound(0), next(0) {}
};
struct SkyMemoryManager;
extern SkyMemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence, BSUntypedPointerHandle_21_5_hNull;
extern SkyColor NiColor_WHITE;
extern float fSecondsBetweenWindowUpdate_uValue_str, fAuroraFadeInStart_uValue_str, fAuroraFadeIn_uValue_str, fAuroraFadeOutStart_uValue_str,
    fAuroraFadeOut_uValue_str;
extern void MemoryManager_UpdateInitState(SkyMemoryManager *, unsigned *) throw();
extern void *MemoryManager_Allocate(SkyMemoryManager *, size_t, unsigned, bool) throw();

class Sky {
public:
  virtual ~Sky();
  SkyRef root, moonsRoot, auroraRoot;
  struct ModelHandle {
    void *entry;
    ModelHandle() : entry(0) {}
  } aurora3d;
  void *exteriorLighting;
  RoomHandle currentRoom, previousRoom;
  float lightingTransition, lightingTimer;
  void *climate, *weather, *lastWeather, *defaultWeather, *overrideWeather,
      *region;
  void *atmosphere, *stars, *sun, *clouds, *masser, *secunda, *precipitation;
  SkyColor colors[19], previousColors[19], previousAmbient[3][2];
  SkyColorA previousSpecular;
  void *previousImageSpace;
  float previousFogDistances[8], previousFogHeight, previousFogPower,
      previousFogClamp;
  float previousFogDensity, lastWetness;
  SkyColor waterFog, sunSpecular;
  float windSpeed, windAngle, windTurbulence, fogDistances[8], fogHeight,
      fogPower, fogClamp, fogDensity;
  float gameHour, lastWeatherUpdate, weatherPct, windDirection,
      windDirectionRange;
  unsigned mode;
  SkySoundList *sounds;
  float flash;
  unsigned __int64 flashTime;
  unsigned moonUpdate;
  float reflectionTimer, accelBegin;
  unsigned flags;
  void *currentMod, *currentMod2, *lastMod, *lastMod2;
  SkyColor ambient[3][2], specular;
  float fresnel, auroraInStart, auroraIn, auroraOutStart, auroraOut;
  SkyRef currentEffect, lastEffect;
  SkyEffectController effects;
  SkyArray cloudTextures, mapCloudTextures, staticReferences;
  Sky();
};

// src: RTTI Sky and the public weather, light and effect member layout.
Sky::Sky() {
  atmosphere = 0;
  stars = 0;
  clouds = 0;
  sun = 0;
  masser = 0;
  secunda = 0;
  precipitation = 0;
  exteriorLighting = 0;
  currentRoom = BSUntypedPointerHandle_21_5_hNull;
  previousRoom = BSUntypedPointerHandle_21_5_hNull;
  lightingTransition = 0;
  lightingTimer = 0;
  root.reset();
  moonsRoot.reset();
  auroraRoot.reset();
  gameHour = 10.0f;
  lastWeatherUpdate = 0;
  mode = 4;
  climate = 0;
  overrideWeather = 0;
  defaultWeather = 0;
  lastWeather = 0;
  weather = 0;
  region = 0;
  windDirection = 0;
  windDirectionRange = 0;
  currentMod = 0;
  lastMod = 0;
  currentMod2 = 0;
  lastMod2 = 0;
  for (unsigned i = 0; i < 19; ++i)
    colors[i] = NiColor_WHITE;
  previousImageSpace = 0;
  sunSpecular = NiColor_WHITE;
  windSpeed = 0;
  windAngle = 1;
  windTurbulence = 0.2f;
  weatherPct = 1;
  accelBegin = 0;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  void *storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(SkySoundList), 0, false);
  sounds = storage ? new (storage) SkySoundList : 0;
  flash = 0;
  moonUpdate = 0;
  reflectionTimer = fSecondsBetweenWindowUpdate_uValue_str;
  flags = 0x20;
  auroraInStart = fAuroraFadeInStart_uValue_str;
  auroraIn = fAuroraFadeIn_uValue_str;
  auroraOutStart = fAuroraFadeOutStart_uValue_str;
  auroraOut = fAuroraFadeOut_uValue_str;
}
}   // namespace ns_Sky_ctor

// @f4 0x14064c980
namespace ns_Sky_SetWetnessEnvMap {
struct Sky_SetWetnessEnvMap_Object;
void Precipitation_SetWetnessEnvMap(Sky_SetWetnessEnvMap_Object* object);

// Reasoned: hands on the object at 0xa0 when there is one.
struct Sky_SetWetnessEnvMap_Owner
{
    void Sky_SetWetnessEnvMap();

    uint8_t               unk00[0xa0];
    Sky_SetWetnessEnvMap_Object* object; // 0xa0
};

void Sky_SetWetnessEnvMap_Owner::Sky_SetWetnessEnvMap()
{
    if (object)
        Precipitation_SetWetnessEnvMap(object);
}
}   // namespace ns_Sky_SetWetnessEnvMap

// @f4 0x14064c9a0
namespace ns_Sky_GetFog {
struct Sky_GetFog_Object;
uint32_t Atmosphere_GetFog(Sky_GetFog_Object* object);

// Reasoned: Atmosphere_GetFog of the object at 0x70, or 0.
struct Sky_GetFog_Owner
{
    uint32_t Sky_GetFog() const;

    uint8_t         unk00[0x70];
    Sky_GetFog_Object* object; // 0x70
};

uint32_t Sky_GetFog_Owner::Sky_GetFog() const
{
    return object ? Atmosphere_GetFog(object) : 0;
}
}   // namespace ns_Sky_GetFog

// @f4 0x14064c9c0
namespace ns_Sky_GetWindUpdateData {
extern SettingT<INISettingCollection> fWindLowestFrequency;
extern SettingT<INISettingCollection> fWindHighestFrequency;
extern SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier;
extern SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier;

class Atmosphere;
class BGSLightingTemplate;
class Clouds;
class Moon;
class Precipitation;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESRegion;
class TESWeather;

class WindUpdateData {
public:
    float fWindDirectionX;  // +0x0
    float fWindDirectionY;  // +0x4
    float fWindMinSpeed;    // +0x8
    float fWindMaxSpeed;    // +0xc
    float fWindFrequency;   // +0x10
};

class Sky {
public:
    virtual ~Sky();

    void GetWindUpdateData(WindUpdateData& arUpdateData) const;

    void* spRoot;          // +0x8
    void* spMoonsRoot;                     // +0x10
    void* spAuroraRoot;                    // +0x18
    void* hAurora3d;                       // +0x20
    BGSLightingTemplate* pExtLightingOverride;  // +0x28
    uint32_t hCurrentRoom;                 // +0x30
    uint32_t hPreviousRoom;                // +0x34
    float fLightingTransition;             // +0x38
    float fLightingTransitionTimer;        // +0x3c
    TESClimate* pCurrentClimate;           // +0x40
    TESWeather* pCurrentWeather;           // +0x48
    TESWeather* pLastWeather;              // +0x50
    TESWeather* pDefaultWeather;           // +0x58
    TESWeather* pOverrideWeather;          // +0x60
    TESRegion* pCurrentRegion;             // +0x68
    Atmosphere* pAtmosphere;               // +0x70
    Stars* pStars;                         // +0x78
    Sun* pSun;                             // +0x80
    Clouds* pClouds;                       // +0x88
    Moon* pMasser;                         // +0x90
    Moon* pSecunda;                        // +0x98
    Precipitation* pPrecip;                // +0xa0
    float SkyColor[19][3];                 // +0xa8  NiColor[19]
    float PrevSkyColorA[19][3];            // +0x18c NiColor[19]
    float PrevDirAmbColorsA[3][2][3];      // +0x270 NiColor[3][2]
    float PrevSpecTintFres[4];             // +0x2b8 NiColorA
    TESImageSpace* pPrevImageSpace;        // +0x2c8
    float fPrevFogDistancesA[8];           // +0x2d0
    float fPrevFogHeight;                  // +0x2f0
    float fPrevFogPower;                   // +0x2f4
    float fPrevFogClamp;                   // +0x2f8
    float fPrevFogHighDensityScale;        // +0x2fc
    float fLastExtWetness;                 // +0x300
    float WaterFogColor[3];                // +0x304 NiColor
    float SunSpecularColor[3];             // +0x310 NiColor
    float fWindSpeed;      // +0x31c
    float fWindAngle;      // +0x320
    float fWindTurbulence; // +0x324
};

// src: PC_PDB_2019 0x14064c9c0
void Sky::GetWindUpdateData(WindUpdateData& arUpdateData) const {
    arUpdateData.fWindFrequency = (1.0f - fWindTurbulence) * fWindLowestFrequency.uValue.f
        + fWindTurbulence * fWindHighestFrequency.uValue.f;
    arUpdateData.fWindMinSpeed = ((1.0f - fWindTurbulence)
        + fWindTurbulence * fWindSpeedLowestLowMultiplier.uValue.f) * fWindSpeed;
    arUpdateData.fWindMaxSpeed = ((1.0f - fWindTurbulence)
        + fWindTurbulence * fWindSpeedHighestHighMultiplier.uValue.f) * fWindSpeed;
    arUpdateData.fWindDirectionX = cosf(fWindAngle);
    arUpdateData.fWindDirectionY = sinf(fWindAngle);
}
}   // namespace ns_Sky_GetWindUpdateData

// @f4 0x14064ca90
namespace ns_Sky_GetVisibilityMult {
// One side of the blend; only its weight is read here.
struct BlendSource {
    float GetWeight() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0xfb4); }
};

struct WeightBlend {
    float Sky_GetVisibilityMult() const;

    float GetProgress() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x360); }
    int32_t GetState() const { return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x36c); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    BlendSource* from;
    BlendSource* to;
};

// Linear interpolation from a to b.
inline float LerpWeight(float a, float b, float t) { return (1.0f - t) * a + b * t; }

// The blended weight while blending (state 3): eases out when falling and in when rising; 1 otherwise.
float WeightBlend::Sky_GetVisibilityMult() const
{
    float result = 1.0f;
    if (GetState() == 3) {
        float weight = from ? from->GetWeight() : 1.0f;
        if (!from || !to)
            return weight;
        float t;
        if (from->GetWeight() > to->GetWeight())
            t = GetProgress() * 2.0f - GetProgress() * GetProgress();
        else
            t = GetProgress() * GetProgress();
        result = LerpWeight(to->GetWeight(), from->GetWeight(), t);
    }
    return result;
}
}   // namespace ns_Sky_GetVisibilityMult

// @f4 0x14064e3e0
namespace ns_Sky_UpdateInterior {
// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) { r = fR; g = fG; b = fB; }
    NiColor operator*(float fScalar) const { return NiColor(fScalar * r, fScalar * g, fScalar * b); }
};

class Sky;

// src: reasoned name (the sky objects' shared update virtual, slot 2)
class SkyObject
{
public:
    virtual ~SkyObject();
    virtual void* GetRoot();
    virtual void Update(Sky* pSky, float afSecondsPassed);
};

class Atmosphere : public SkyObject {};
class Sun : public SkyObject {};

// src: PC_PDB_2019 (class Sky, 1152 bytes; only the members used here are named)
class Sky
{
public:
    virtual ~Sky();
    void UpdateColors();
    void UpdateFog();
    void UpdateInterior(float afSecondsPassed);

    uint8_t pad08[0x68];
    Atmosphere* pAtmosphere;     // +0x70
    void* pStars;                // +0x78
    Sun* pSun;                   // +0x80
    uint8_t pad88[0x20];
    NiColor SkyColor[19];        // +0xa8
    uint8_t pad18c[0x190];
    float fWindSpeed;            // +0x31c
    float fWindAngle;            // +0x320
    float fWindTurbulence;       // +0x324
    uint8_t pad328[0x158];
};

extern SettingT<INISettingCollection> fWindInteriorCellSpeed;
extern SettingT<INISettingCollection> fWindInteriorCellTurbulence;
extern SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier;
extern SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier;

// Interior sky color and the wind values handed to the renderer (names not in the symbols).
extern NiColor BSShaderManager_kBackgroundColor;
extern float BSShaderManager_fWindMagnitude;
extern float BSShaderManager_fWindMaxSpeed;
extern float BSShaderManager_fWindFrequency;
extern float BSShaderManager_fWindAngle;
extern float BSShaderManager_fWindMinSpeed;

// src: PC_PDB_2019 0x14064e3e0
void Sky::UpdateInterior(float afSecondsPassed)
{
    UpdateColors();
    UpdateFog();

    if (pAtmosphere)
        pAtmosphere->Update(this, afSecondsPassed);

    if (pSun)
        pSun->Update(this, afSecondsPassed);

    // Q14: the color is copied into a local before scaling (the game loads all three components first)
    NiColor kColor = SkyColor[12];
    BSShaderManager_kBackgroundColor = kColor * 0.83333f;

    // Q14: speed, turbulence, then angle (this order gives the game's store and reload pattern)
    fWindSpeed = fWindInteriorCellSpeed.uValue.f;
    fWindTurbulence = fWindInteriorCellTurbulence.uValue.f;
    fWindAngle = 0.0f;

    BSShaderManager_fWindMagnitude = fWindSpeed;
    BSShaderManager_fWindFrequency = fWindTurbulence;
    BSShaderManager_fWindMinSpeed = ((1.0f - fWindTurbulence) + fWindTurbulence * fWindSpeedLowestLowMultiplier.uValue.f) * fWindSpeed;
    BSShaderManager_fWindMaxSpeed = ((1.0f - fWindTurbulence) + fWindTurbulence * fWindSpeedHighestHighMultiplier.uValue.f) * fWindSpeed;
    BSShaderManager_fWindAngle = fWindAngle;
}
}   // namespace ns_Sky_UpdateInterior

// @f4 0x140651870
namespace ns_Sky_InitMoons {
struct Sky;
struct Object2;
struct Object3;
struct Object4;

struct Sky
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    Object2* pCurrentClimate; // +0x40
    uint8_t pad48[0x48];
    Object3* pMasser; // +0x90
    Object4* pSecunda; // +0x98
};

struct Object2
{
    uint8_t pad0[0x85];
    unsigned char m85; // +0x85
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

extern float fMasserAngleFadeStart_uValue_str;
extern float fMasserAngleFadeEnd_uValue_str;
extern float fMasserAngleShadowEarlyFade_uValue_str;
extern float fMasserSpeed_uValue_str;
extern float fMasserZOffset_uValue_str;
extern float fSecundaAngleFadeStart_uValue_str;
extern float fSecundaAngleFadeEnd_uValue_str;
extern float fSecundaAngleShadowEarlyFade_uValue_str;
extern float fSecundaSpeed_uValue_str;
extern float fSecundaZOffset_uValue_str;
extern int iMasserSize_uValue_str;
extern int iSecundaSize_uValue_str;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* Moon_ctor(void*, const char*, float, float, float, float, float, int);
void* Moon_Init(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void Sky_InitMoons(Sky* apThis)
{
    void* result;
    void* result2;
    void* result3;
    void* value5;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* value11;
    void* result8;
    void* value12;
    void* result9;
    if (apThis->pCurrentClimate != 0)
    {
        if ((apThis->pCurrentClimate->m85 & 0x80) != 0)
        {
            if (apThis->pMasser != 0)
            {
                goto L_f9;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                result = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xd8, 0, 0);
            void* value4;
            if (result2 != 0)
            {
                result3 = Moon_ctor(result2, "Masser", fMasserAngleFadeStart_uValue_str, fMasserAngleFadeEnd_uValue_str, fMasserAngleShadowEarlyFade_uValue_str, fMasserSpeed_uValue_str, fMasserZOffset_uValue_str, iMasserSize_uValue_str);
                value4 = result3;
            }
            else
            {
                value4 = 0;
            }
            value5 = apThis->m10;
            apThis->pMasser = (Object3*)value4;
            result4 = Moon_Init(value4, value5);
        }
        else
        {
            if (apThis->pMasser != 0)
            {
                result5 = apThis->pMasser->vf0(1);
            }
            apThis->pMasser = 0;
        }
        L_f9: ;
        if ((apThis->pCurrentClimate->m85 & 0x40) != 0)
        {
            if (apThis->pSecunda != 0)
            {
                return;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                result6 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result7 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xd8, 0, 0);
            value11 = 0;
            if (result7 != 0)
            {
                result8 = Moon_ctor(result7, "Secunda", fSecundaAngleFadeStart_uValue_str, fSecundaAngleFadeEnd_uValue_str, fSecundaAngleShadowEarlyFade_uValue_str, fSecundaSpeed_uValue_str, fSecundaZOffset_uValue_str, iSecundaSize_uValue_str);
                value11 = result8;
            }
            value12 = apThis->m10;
            apThis->pSecunda = (Object4*)value11;
            Moon_Init(value11, value12);
            return;
        }
        if (apThis->pSecunda != 0)
        {
            result9 = apThis->pSecunda->vf0(1);
        }
        apThis->pSecunda = 0;
    }
}
}   // namespace ns_Sky_InitMoons

// @f4 0x140651a60
namespace ns_Sky_SetWeatherExternal {
// The engine singleton whose +0x48 slot tracks the attached object.
// src: reasoned name
struct GlobalObject {
    uint8_t pad000[0x48];
    void*   field48;   // +0x48
};

// The object being attached / detached.  src: reasoned name
struct Attachment {
    uint8_t  pad000[0x48];
    void*    field48;   // +0x48  current attachment
    void*    field50;   // +0x50
    void*    field58;   // +0x58
    void*    field60;   // +0x60
    void*    field68;   // +0x68
    uint8_t  pad070[0x2f0];
    uint32_t field360;  // +0x360
    uint8_t  pad364[0x2c];
    uint32_t field390;  // +0x390
    uint32_t field394;  // +0x394
};

extern "C" GlobalObject* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern "C" void Sky_ForceWeather(Attachment* self, void* a2, bool a3, bool a4);

// Attaches or clears the attachment flags.  src: reasoned name
void Sky_SetWeatherExternal(Attachment* self, void* a2, bool a3, bool a4)
{
    if (self->field48 != NULL)
    {
        if (a3)
        {
            self->field60 = a2;
        }
        else
        {
            self->field58 = a2;
            BSTSingletonSDMBase_pinstanceS_PlayerRegionState->field48 = NULL;
            self->field68 = NULL;
        }

        if (!a4)
            return;

        if (self->field50 != NULL && (self->field394 & 8) == 0)
        {
            self->field394 |= 8;
            self->field390 = self->field360;
            return;
        }

        if (self->field50 != NULL)
            return;

        self->field394 &= ~8;
        self->field390 = 0;
        return;
    }

    Sky_ForceWeather(self, a2, a3, a4);
}
}   // namespace ns_Sky_SetWeatherExternal

// @f4 0x140651ae0
namespace ns_Sky_ResetWeather {
struct Object;
struct Type1_50;
struct Type;
struct Local8;
struct LocalType;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	Type1_50* p50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	char pad70[0x18];
	unsigned __int64 u88;
	char pad90[0x10];
	unsigned __int64 ua0;
	char pada8[0x2e8];
	unsigned int u390;
	unsigned int u394;
};

struct Type1_50
{
	char pad00[0xdb8];
	unsigned __int64 udb8;
};

struct Member110_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x110];
	Member110_Type k110;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct LocalType
{
	char pad00[0x2f8];
	unsigned __int64 u2f8;
};

extern Type* pPlayer_2;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern LocalType* BSShaderManager_St;
unsigned char MagicTarget_IsSpellTarget(void*, unsigned __int64);
void MagicTarget_Dispel_BSPointerHandle(void*, unsigned __int64, void*, unsigned int);
void Clouds_RemoveTextures(unsigned __int64);
void Clouds_ClearTransTextures(unsigned __int64);
void Precipitation_FlushAll(unsigned __int64);
void Sky_UpdateHDRValues(Object*);
void Sky_ClearReferenceEffects(Object*);
void Sky_ClearSounds(Object*, unsigned int);

void Sky_ResetWeather(Object* apThis)
{
	Local8 kLocal8;
	Type1_50* v0 = apThis->p50;
	if (v0)
	{
	unsigned __int64 v1 = v0->udb8;
	if (v1)
	{
	unsigned char r0 = MagicTarget_IsSpellTarget(&pPlayer_2->k110, v1);
	if ((unsigned char)r0)
	{
	kLocal8.u0 = BSUntypedPointerHandle_21_5_hNull;
	MagicTarget_Dispel_BSPointerHandle(&pPlayer_2->k110, v1, &kLocal8, 0);
	}
	}
	}
	unsigned __int64 v2 = apThis->u88;
	apThis->u394 = apThis->u394 & 0xfffffff7;
	apThis->u60 = 0;
	apThis->u58 = 0;
	apThis->p50 = 0;
	apThis->u48 = 0;
	apThis->u68 = 0;
	apThis->u390 = 0;
	if (v2)
	{
	Clouds_RemoveTextures(v2);
	Clouds_ClearTransTextures(apThis->u88);
	}
	unsigned __int64 v3 = apThis->ua0;
	if (v3)
	{
	Precipitation_FlushAll(v3);
	}
	LocalType* v4 = BSShaderManager_St;
	if (v4)
	{
	v4->u2f8 = 0;
	}
	Sky_UpdateHDRValues(apThis);
	Sky_ClearReferenceEffects(apThis);
	Sky_ClearSounds(apThis, 0);
	apThis->u394 = apThis->u394 & 0xffbfffff;
}
}   // namespace ns_Sky_ResetWeather

// @f4 0x140651be0
namespace ns_Sky_ForceWeather {
struct Object;
struct Type;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	char pad68[0x2f0];
	float f358;
	float f35c;
	unsigned int u360;
	char pad364[0x30];
	unsigned int u394;
};

struct Type
{
	char pad00[0x48];
	unsigned __int64 u48;
};

extern Type* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
void Sky_ResetWeather();
float Calendar_GetHour(unsigned __int64);

unsigned int Sky_ForceWeather(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	Sky_ResetWeather();
	apThis->u48 = auiArg1;
	if ((unsigned char)((unsigned char)auiArg2))
	{
	apThis->u60 = auiArg1;
	apThis->u58 = 0;
	}
	else
	{
	apThis->u58 = auiArg1;
	apThis->u60 = 0;
	}
	apThis->u50 = 0;
	apThis->u360 = 0x3f800000;
	BSTSingletonSDMBase_pinstanceS_PlayerRegionState->u48 = 0;
	float r1 = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
	unsigned int v0 = apThis->u394;
	apThis->f358 = r1;
	apThis->f35c = r1;
	apThis->u394 = (v0 & 0xfffffffe) | 2;
	return (v0 & 0xfffffffe) | 2;
}
}   // namespace ns_Sky_ForceWeather

// @f4 0x140651c80
namespace ns_Sky_ReleaseWeatherOverride {
struct Sky_ReleaseWeatherOverride_Target
{
    uint8_t unk00[0x60];
    uint64_t unk60;
    uint8_t unk68[0x32c];
    uint32_t unk394;
};

extern "C" void Sky_ReleaseWeatherOverride(Sky_ReleaseWeatherOverride_Target* self)
{
    if (self->unk60 != 0)
    {
        self->unk394 |= 0x200000;
        self->unk60 = 0;
    }
}
}   // namespace ns_Sky_ReleaseWeatherOverride

// @f4 0x140651cb0
namespace ns_Sky_DetermineDefaultWeather {
extern "C" void* TESWeatherList_GetRandomWeather(void* self);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

extern "C" void* Sky_DetermineDefaultWeather(void* self, uint8_t force)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<void**>(p + 0x58) == nullptr || force != 0) {
        void* obj = *reinterpret_cast<void**>(p + 0x40);
        void* result = TESWeatherList_GetRandomWeather(reinterpret_cast<uint8_t*>(obj) + 0x50);
        *reinterpret_cast<void**>(p + 0x58) = result;
    }
    if (*reinterpret_cast<void**>(p + 0x58) == nullptr) {
        void* result = TESForm_GetFormByNumericID(0x15E);
        *reinterpret_cast<void**>(p + 0x58) = result;
    }
    return *reinterpret_cast<void**>(p + 0x58);
}
}   // namespace ns_Sky_DetermineDefaultWeather

// @f4 0x140652b00
namespace ns_Sky_UpdateFogFromTemplate {
// Object whose nine output values are blended between two sampled sets.
struct BlendOwner
{
    char pad00[0x38];
    float blendFactor;          // 0x38
    char pad3C[0x2D0 - 0x3C];
    float fixed0;               // 0x2D0
    float fixed1;               // 0x2D4
    char pad2D8[0x2E0 - 0x2D8];
    float fixed2;               // 0x2E0
    float fixed3;               // 0x2E4
    float fixed4;               // 0x2E8
    float fixed5;               // 0x2EC
    char pad2F0[0x2F4 - 0x2F0];
    float fixed6;               // 0x2F4
    float fixed7;               // 0x2F8
    float fixed8;               // 0x2FC
    char pad300[0x328 - 0x300];
    float outPair[2];           // 0x328
    char pad330[0x338 - 0x330];
    float outQuad[4];           // 0x338
    char pad348[0x34C - 0x348];
    float out6;                 // 0x34C
    float out7;                 // 0x350
    float out8;                 // 0x354
    char pad358[0x394 - 0x358];
    unsigned int flags;         // 0x394

    bool UsesFixedSource() const { return ((flags >> 23) & 1) != 0; }
};

void* Sky_GetCurrentRoomLightingTemplate(BlendOwner* owner);
void* Sky_GetPreviousRoomLightingTemplate(BlendOwner* owner);
void Sky_GetFogValuesFromTemplate(BlendOwner* owner, void* source, float* v0, float* v1, float* v2, float* v3,
                   float* v4, float* v5, float* v6, float* v7, float* v8);

void Sky_UpdateFogFromTemplate(BlendOwner* owner)
{
    if (!(owner->blendFactor <= 0.0f))
    {
        float from0 = 0.0f, to0 = 0.0f;
        float from1 = 0.0f, to1 = 0.0f;
        float from2 = 0.0f, to2 = 0.0f;
        float from3 = 0.0f, to3 = 0.0f;
        float from4 = 0.0f, to4 = 0.0f;
        float from5 = 0.0f, to5 = 0.0f;
        float from6 = 0.0f, to6 = 0.0f;
        float from7 = 0.0f, to7 = 0.0f;
        float from8 = 0.0f, to8 = 0.0f;

        Sky_GetFogValuesFromTemplate(owner, Sky_GetCurrentRoomLightingTemplate(owner), &to0, &to1, &to2, &to3, &to4, &to5, &to6, &to7, &to8);

        if (owner->UsesFixedSource())
        {
            from0 = owner->fixed0;
            from1 = owner->fixed1;
            from2 = owner->fixed2;
            from3 = owner->fixed3;
            from4 = owner->fixed4;
            from5 = owner->fixed5;
            from6 = owner->fixed6;
            from7 = owner->fixed7;
            from8 = owner->fixed8;
        }
        else
        {
            Sky_GetFogValuesFromTemplate(owner, Sky_GetPreviousRoomLightingTemplate(owner), &from0, &from1, &from2, &from3, &from4, &from5, &from6,
                          &from7, &from8);
        }

        owner->outPair[0] = (to0 - from0) * owner->blendFactor + from0;
        owner->outPair[1] = (to1 - from1) * owner->blendFactor + from1;
        owner->outQuad[0] = (to2 - from2) * owner->blendFactor + from2;
        owner->outQuad[1] = (to3 - from3) * owner->blendFactor + from3;
        owner->outQuad[2] = (to4 - from4) * owner->blendFactor + from4;
        owner->outQuad[3] = (to5 - from5) * owner->blendFactor + from5;
        owner->out6 = (to6 - from6) * owner->blendFactor + from6;
        owner->out7 = (to7 - from7) * owner->blendFactor + from7;
        owner->out8 = (to8 - from8) * owner->blendFactor + from8;
    }
    else
    {
        Sky_GetFogValuesFromTemplate(owner, Sky_GetCurrentRoomLightingTemplate(owner), &owner->outPair[0], &owner->outPair[1], &owner->outQuad[0], &owner->outQuad[1],
                      &owner->outQuad[2], &owner->outQuad[3], &owner->out6, &owner->out7, &owner->out8);
    }
}
}   // namespace ns_Sky_UpdateFogFromTemplate

// @f4 0x140652f40
namespace ns_Sky_SetDirectionalAmbientBlend {
class NiColor
{
  public:
    float r, g, b;
    NiColor& operator+=(const NiColor& rhs)
    {
        r += rhs.r;
        g += rhs.g;
        b += rhs.b;
        return *this;
    }
    NiColor& operator*=(float fScalar)
    {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }
    NiColor operator+(const NiColor& rhs) const
    {
        NiColor out(*this);
        out += rhs;
        return out;
    }
    NiColor operator*(float fScalar) const
    {
        NiColor out(*this);
        out *= fScalar;
        return out;
    }
};

class BGSDirectionalAmbientLightingColors
{
  public:
    unsigned uiColorValuesA[7];
    float fFresnelPower;
};

class TESWeather
{
  public:
    enum ColorTime
    {
    };
    unsigned char weatherData[0xe78];
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];
};

class Sky
{
  public:
    struct COLOR_BLEND
    {
        unsigned uiRGBVal[4];
        float fBlend[4];
    };
    unsigned char skyState[0x3b8];
    NiColor DirectionalAmbientColorsA[3][2], AmbientSpecularTint;
    float fAmbientSpecularFresnel;
    void SetDirectionalAmbientBlend(COLOR_BLEND* apColorBlend, TESWeather* apCurrentWeather,
                                    TESWeather* apLastWeather, TESWeather::ColorTime aeTime1,
                                    TESWeather::ColorTime aeTime2);
};

extern void BSShaderManager_SetDirectionalAmbientColors(const NiColor (*const aColorA)[2], const NiColor& arSpecularTint,
                          float afFresnelTerm);

// src: PC_PDB_2019 0x140652f40
void Sky::SetDirectionalAmbientBlend(COLOR_BLEND* apColorBlend, TESWeather* apCurrentWeather,
                                     TESWeather* apLastWeather, TESWeather::ColorTime aeTime1,
                                     TESWeather::ColorTime aeTime2)
{
    if (!apCurrentWeather)
        return;

    const float channelScale = 1.0f / 255.0f;
    for (unsigned i = 0; i < 7; ++i)
    {
        NiColor& out = i == 6 ? AmbientSpecularTint : DirectionalAmbientColorsA[i / 2][i % 2];
        const unsigned firstPacked =
                           apCurrentWeather->DirectionalAmbientLightingColors[aeTime1].uiColorValuesA[i],
                       secondPacked =
                           apCurrentWeather->DirectionalAmbientLightingColors[aeTime2].uiColorValuesA[i];

        NiColor firstColor;
        firstColor.r = static_cast<unsigned char>(firstPacked);
        firstColor.g = static_cast<unsigned char>(static_cast<unsigned short>(firstPacked) >> 8);
        firstColor.b = static_cast<unsigned char>(firstPacked >> 16);
        NiColor secondColor;
        secondColor.r = static_cast<unsigned char>(secondPacked);
        secondColor.g = static_cast<unsigned char>(static_cast<unsigned short>(secondPacked) >> 8);
        secondColor.b = static_cast<unsigned char>(secondPacked >> 16);

        firstColor *= channelScale;
        secondColor *= channelScale;
        out = firstColor * apColorBlend->fBlend[0] + secondColor * apColorBlend->fBlend[1];

        if (apLastWeather)
        {
            const unsigned firstPacked =
                               apLastWeather->DirectionalAmbientLightingColors[aeTime1].uiColorValuesA[i],
                           secondPacked =
                               apLastWeather->DirectionalAmbientLightingColors[aeTime2].uiColorValuesA[i];

            NiColor firstColor;
            firstColor.r = static_cast<unsigned char>(firstPacked);
            firstColor.g = static_cast<unsigned char>(static_cast<unsigned short>(firstPacked) >> 8);
            firstColor.b = static_cast<unsigned char>(firstPacked >> 16);
            NiColor secondColor;
            secondColor.r = static_cast<unsigned char>(secondPacked);
            secondColor.g = static_cast<unsigned char>(static_cast<unsigned short>(secondPacked) >> 8);
            secondColor.b = static_cast<unsigned char>(secondPacked >> 16);

            firstColor *= channelScale;
            secondColor *= channelScale;
            out += firstColor * apColorBlend->fBlend[2] + secondColor * apColorBlend->fBlend[3];
        }
    }

    fAmbientSpecularFresnel =
        apCurrentWeather->DirectionalAmbientLightingColors[aeTime1].fFresnelPower * apColorBlend->fBlend[0] +
        apCurrentWeather->DirectionalAmbientLightingColors[aeTime2].fFresnelPower * apColorBlend->fBlend[1];

    if (apLastWeather)
        fAmbientSpecularFresnel +=
            apLastWeather->DirectionalAmbientLightingColors[aeTime1].fFresnelPower * apColorBlend->fBlend[2] +
            apLastWeather->DirectionalAmbientLightingColors[aeTime2].fFresnelPower * apColorBlend->fBlend[3];

    BSShaderManager_SetDirectionalAmbientColors(DirectionalAmbientColorsA, AmbientSpecularTint, fAmbientSpecularFresnel);
}
}   // namespace ns_Sky_SetDirectionalAmbientBlend

// @f4 0x140653280
namespace ns_Sky_FillColorBlend {
class Sky;
namespace TESWeather {
enum ColorTime {};
}
void GetTimes(float, TESWeather::ColorTime &, TESWeather::ColorTime &, float &, float &, float, float, float, float);
class Sky {
public:
    struct COLOR_BLEND;
public:
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2);
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
};

extern float Sky_GetSunriseEnd_fcache;
extern float Sky_GetSunsetBegin_fcache;

// src: PC_PDB_2019 0x140653280
void Sky::FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&aColorBlend;
    uint32_t * a2 = (uint32_t *)&aeTime1;
    uint32_t * a3 = (uint32_t *)&aeTime2;
    uint8_t *v1;
    float v2;
    float v3;
    float v4;
    float v5;

    if (((*(uint32_t *)(self + 0x394) & 0x800) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        Sky_GetSunsetBegin_fcache = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x82) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffff7ff;
    }
    v2 = Sky_GetSunsetBegin_fcache;
    if (((*(uint32_t *)(self + 0x394) & 0x400) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        Sky_GetSunriseEnd_fcache = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x81) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffffbff;
    }
    v3 = Sky_GetSunriseEnd_fcache;
    v1 = a1 + 0x14;
    v4 = ((Sky *)(self))->GetEndSunsetColors();
    v5 = ((Sky *)(self))->GetBeginSunriseColors();
    GetTimes(*(float *)(self + 0x358), *(TESWeather::ColorTime *)(a2), *(TESWeather::ColorTime *)(a3), *(float *)((float *)(a1 + 0x10)), *(float *)((float *)v1), v5, v3, v2, v4);
    v2 = *(float *)(a1 + 0x10);
    v3 = *(float *)(a1 + 0x14);
    *(float *)(a1 + 0x18) = v2;
    *(float *)(a1 + 0x1c) = v3;
    *(float *)(a1 + 0x10) = v2 * *(float *)(self + 0x360);
    *(float *)v1 = v3 * *(float *)(self + 0x360);
    *(float *)(a1 + 0x18) = (1.0f - *(float *)(self + 0x360)) * v2;
    *(float *)(a1 + 0x1c) = (1.0f - *(float *)(self + 0x360)) * v3;
    return;
}
}   // namespace ns_Sky_FillColorBlend

// @f4 0x140653420
namespace ns_Sky_FillColorBlend_float {
class Sky;
namespace TESWeather {
enum ColorTime {};
}
void GetTimes(float, TESWeather::ColorTime &, TESWeather::ColorTime &, float &, float &, float, float, float, float);
class Sky {
public:
    struct COLOR_BLEND;
public:
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct);
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
};

extern float Sky_GetSunriseEnd_fcache;
extern float Sky_GetSunsetBegin_fcache;

// src: PC_PDB_2019 0x140653420
void Sky::FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&aColorBlend;
    uint32_t * a2 = (uint32_t *)&aeTime1;
    uint32_t * a3 = (uint32_t *)&aeTime2;
    uint8_t *v1;
    float v2;
    float v3;
    float v4;
    float v5;

    if (((*(uint32_t *)(self + 0x394) & 0x800) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        Sky_GetSunsetBegin_fcache = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x82) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffff7ff;
    }
    v2 = Sky_GetSunsetBegin_fcache;
    if (((*(uint32_t *)(self + 0x394) & 0x400) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        Sky_GetSunriseEnd_fcache = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x81) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffffbff;
    }
    v3 = Sky_GetSunriseEnd_fcache;
    v1 = a1 + 0x14;
    v4 = ((Sky *)(self))->GetEndSunsetColors();
    v5 = ((Sky *)(self))->GetBeginSunriseColors();
    GetTimes(*(float *)(self + 0x358), *(TESWeather::ColorTime *)(a2), *(TESWeather::ColorTime *)(a3), *(float *)((float *)(a1 + 0x10)), *(float *)((float *)v1), v5, v3, v2, v4);
    v2 = *(float *)(a1 + 0x10);
    v3 = *(float *)(a1 + 0x14);
    *(float *)(a1 + 0x10) = v2 * aWeatherPct;
    *(float *)v1 = v3 * aWeatherPct;
    *(float *)(a1 + 0x18) = (1.0f - aWeatherPct) * v2;
    *(float *)(a1 + 0x1c) = (1.0f - aWeatherPct) * v3;
    return;
}
}   // namespace ns_Sky_FillColorBlend_float

// @f4 0x1406535b0
namespace ns_Sky_FillColorBlendColors {
struct Grid
{
    uint8_t unknown000[0xac8];
    uint32_t unknownac8[1];
};

struct Output
{
    uint32_t values[4];
};

void Sky_FillColorBlendColors(void* object, Output* result, Grid* first, Grid* second, int column, int* firstIndex, int* secondIndex)
{
    if (first != nullptr)
    {
        result->values[0] = first->unknownac8[*firstIndex + (int64_t)column * 8];
        result->values[1] = first->unknownac8[*secondIndex + (int64_t)column * 8];
        if (second != nullptr)
        {
            result->values[2] = second->unknownac8[*firstIndex + (int64_t)column * 8];
            result->values[3] = second->unknownac8[*secondIndex + (int64_t)column * 8];
        }
        else
        {
            result->values[2] = 0;
            result->values[3] = 0;
        }
    }
}
}   // namespace ns_Sky_FillColorBlendColors

// @f4 0x140653620
namespace ns_Sky_FillCloudColorBlendColors {
class TESWeather;
void Sky_FillCloudColorBlendColors(uint8_t *self,uint8_t *a1,float *a2,uint8_t *a3,uint8_t *a4, int a5,uint32_t *a6,uint32_t *a7);
class TESWeather {
public:
    enum ColorTime {};
public:
    unsigned int GetCloudColor(unsigned int, TESWeather::ColorTime) const;
    float GetCloudAlpha(unsigned int, TESWeather::ColorTime) const;
};

void Sky_FillCloudColorBlendColors(uint8_t *self,uint8_t *a1,float *a2,uint8_t *a3,uint8_t *a4, int a5,uint32_t *a6,uint32_t *a7)
{
    uint32_t v1;
    float v2;

    if (a3 != (uint8_t *)0x0) {
        v1 = ((TESWeather *)(a3))->GetCloudColor(a5, (TESWeather::ColorTime)(*a6));
        *(uint32_t *)a1 = v1;
        v1 = ((TESWeather *)(a3))->GetCloudColor(a5, (TESWeather::ColorTime)(*a7));
        *(uint32_t *)(a1 + 4) = v1;
        v2 = ((TESWeather *)(a3))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a6));
        *a2 = v2 * *(float *)(a1 + 0x10);
        v2 = ((TESWeather *)(a3))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a7));
        *a2 = v2 * *(float *)(a1 + 0x14) + *a2;
        if (a4 != (uint8_t *)0x0) {
            v1 = ((TESWeather *)(a4))->GetCloudColor(a5, (TESWeather::ColorTime)(*a6));
            *(uint32_t *)(a1 + 8) = v1;
            v1 = ((TESWeather *)(a4))->GetCloudColor(a5, (TESWeather::ColorTime)(*a7));
            *(uint32_t *)(a1 + 0xc) = v1;
            v2 = ((TESWeather *)(a4))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a6));
            *a2 = v2 * *(float *)(a1 + 0x18) + *a2;
            v2 = ((TESWeather *)(a4))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a7));
            *a2 = v2 * *(float *)(a1 + 0x1c) + *a2;
            if (*(int *)a1 == 0) {
                *(uint32_t *)a1 = *(uint32_t *)(a1 + 8);
            }
            if (*(int *)(a1 + 4) == 0) {
                *(uint32_t *)(a1 + 4) = *(uint32_t *)(a1 + 0xc);
            }
            if (*(int *)(a1 + 8) == 0) {
                *(uint32_t *)(a1 + 8) = *(uint32_t *)a1;
            }
            if (*(int *)(a1 + 0xc) == 0) {
                *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
            }
        }
        else {
            *(uint32_t *)(a1 + 8) = 0;
            *(uint32_t *)(a1 + 0xc) = 0;
        }
    }
    return;
}
}   // namespace ns_Sky_FillCloudColorBlendColors

// @f4 0x140653760
namespace ns_Sky_FindWeatherOfType {
struct SubTarget {
    uint64_t unk00;
};

struct Component {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SubTarget sub;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Component* component;
};

struct Player {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* source;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* fallback;
};

extern Player* tes_2;
extern Holder* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
void* TESObjectCELL_GetSkyRegion(void* source);
int32_t TESRegion_GetWeatherOfType(void* target, uint32_t value);
int32_t TESWeatherList_GetWeatherOfType(SubTarget* target, uint32_t value);

int32_t Sky_FindWeatherOfType(Owner* self, uint32_t value)
{
    void* found = 0;
    void* source = tes_2->source;
    if (source)
        found = TESObjectCELL_GetSkyRegion(source);
    if (!found)
        found = BSTSingletonSDMBase_pinstanceS_PlayerRegionState->fallback;
    if (found)
        return TESRegion_GetWeatherOfType(found, value);
    Component* component = self->component;
    if (component)
        return TESWeatherList_GetWeatherOfType(&component->sub, value);
    return 0;
}
}   // namespace ns_Sky_FindWeatherOfType

// @f4 0x1406537e0
namespace ns_Sky_GetColorsFromTemplate {
struct NiColor {
    float red, green, blue;
    NiColor& operator=(const NiColor& color)
    {
        red = color.red;
        green = color.green;
        blue = color.blue;
        return *this;
    }
};

class BGSLightingTemplate;
class TESObjectCELL;
class TES {
public:
    uint8_t unknown00[0x58];
    TESObjectCELL* interiorCell;
};

class Sky {
public:
    uint8_t unknown00[0x28];
    BGSLightingTemplate* extLightingOverride;
    uint8_t unknown30[0x78];
    enum ColorSlot {
        FogNear = 1, Ambient = 3, Directional = 4, FogFar = 12, FogHighNear = 17, FogHighFar = 18
    };
    NiColor skyColor[19];

    void GetLightingColors(BGSLightingTemplate* lighting, NiColor& directional, NiColor& ambient,
                           NiColor& fogNear, NiColor& fogFar, NiColor& fogHighNear, NiColor& fogHighFar);
};

extern TES* tes_2;
Sky* Sky_GetInstance();
void BGSLightingTemplate_GetDataDirectionalColor(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataAmbientColor(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorNear(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorFar(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorHighNear(const BGSLightingTemplate* lighting, NiColor& color);
void BGSLightingTemplate_GetDataFogColorHighFar(const BGSLightingTemplate* lighting, NiColor& color);
void TESObjectCELL_GetDataDirectionalColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataAmbientColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogNearColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogFarColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogHighNearColor(const TESObjectCELL* cell, NiColor& color);
void TESObjectCELL_GetDataFogHighFarColor(const TESObjectCELL* cell, NiColor& color);

// src: CommonLibF4 Sky, TES and INTERIOR_DATA layouts. Each template getter reads the associated packed color.
void Sky::GetLightingColors(BGSLightingTemplate* lighting, NiColor& directional, NiColor& ambient,
                            NiColor& fogNear, NiColor& fogFar, NiColor& fogHighNear, NiColor& fogHighFar)
{
    if (lighting) {
        BGSLightingTemplate_GetDataDirectionalColor(lighting, directional);
        BGSLightingTemplate_GetDataAmbientColor(lighting, ambient);
        BGSLightingTemplate_GetDataFogColorNear(lighting, fogNear);
        BGSLightingTemplate_GetDataFogColorFar(lighting, fogFar);
        BGSLightingTemplate_GetDataFogColorHighNear(lighting, fogHighNear);
        BGSLightingTemplate_GetDataFogColorHighFar(lighting, fogHighFar);
    } else if (TESObjectCELL* cell = tes_2->interiorCell) {
        TESObjectCELL_GetDataDirectionalColor(cell, directional);
        TESObjectCELL_GetDataAmbientColor(tes_2->interiorCell, ambient);
        TESObjectCELL_GetDataFogNearColor(tes_2->interiorCell, fogNear);
        TESObjectCELL_GetDataFogFarColor(tes_2->interiorCell, fogFar);
        TESObjectCELL_GetDataFogHighNearColor(tes_2->interiorCell, fogHighNear);
        TESObjectCELL_GetDataFogHighFarColor(tes_2->interiorCell, fogHighFar);
    } else if (extLightingOverride) {
        BGSLightingTemplate_GetDataDirectionalColor(extLightingOverride, directional);
        BGSLightingTemplate_GetDataAmbientColor(extLightingOverride, ambient);
        BGSLightingTemplate_GetDataFogColorNear(extLightingOverride, fogNear);
        BGSLightingTemplate_GetDataFogColorFar(extLightingOverride, fogFar);
        BGSLightingTemplate_GetDataFogColorHighNear(extLightingOverride, fogHighNear);
        BGSLightingTemplate_GetDataFogColorHighFar(extLightingOverride, fogHighFar);
    } else {
        directional = Sky_GetInstance()->skyColor[Directional];
        ambient = Sky_GetInstance()->skyColor[Ambient];
        fogNear = Sky_GetInstance()->skyColor[FogNear];
        fogFar = Sky_GetInstance()->skyColor[FogFar];
        fogHighNear = Sky_GetInstance()->skyColor[FogHighNear];
        fogHighFar = Sky_GetInstance()->skyColor[FogHighFar];
    }
}
}   // namespace ns_Sky_GetColorsFromTemplate

// @f4 0x140653a20
namespace ns_Sky_GetFogValuesFromTemplate {
class BGSLightingTemplate;
class TESClimate;
class TESWeather;
class TESRegion;
class Atmosphere;
class Stars;
class Sun;
class Clouds;
class Moon;
class Precipitation;
class TESImageSpace;

class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class TESObjectCELL
{
public:
    float GetDataFogNearPlane();
    float GetDataFogFarPlane();
    float GetDataFogHeightMid();
    float GetDataFogHeightRange();
    float GetDataFogFarHeightMid();
    float GetDataFogFarHeightRange();
    float GetDataFogPower();
    float GetDataFogClamp();
    float GetDataFogHighDensityScale();
};

class TES
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* interiorCell;  // +0x58

    TESObjectCELL* GetInteriorCell() const { return interiorCell; }
};

extern "C" TES* tes_2;

extern "C" float BGSLightingTemplate_GetDataFogNearPlane(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogFarPlane(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogHeightMid(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogHeightRange(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogFarHeightMid(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogFarHeightRange(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogPower(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogClamp(BGSLightingTemplate*);
extern "C" float BGSLightingTemplate_GetDataFogHighDensityScale(BGSLightingTemplate*);

class Sky
{
public:
    virtual ~Sky();

    static Sky* GetInstance();

    void GetFogValuesFromTemplate(BGSLightingTemplate* apTemplate, float& afFogNear, float& afFogFar,
                                  float& afFogHeightMid, float& afFogHeightRange, float& afFogFarHeightMid,
                                  float& afFogFarHeightRange, float& afFogPower, float& afFogClamp,
                                  float& afFogHighDensityScale);

    void* spRoot;                               // +0x08 NiPointer<BSMultiBoundNode>
    void* spMoonsRoot;                          // +0x10 NiPointer<NiNode>
    void* spAuroraRoot;                         // +0x18 NiPointer<NiNode>
    void* hAurora3d;                            // +0x20 model resource handle
    BGSLightingTemplate* pExtLightingOverride;  // +0x28
    uint32_t hCurrentRoom;                      // +0x30
    uint32_t hPreviousRoom;                     // +0x34
    float fLightingTransition;                  // +0x38
    float fLightingTransitionTimer;             // +0x3c
    TESClimate* pCurrentClimate;                // +0x40
    TESWeather* pCurrentWeather;                // +0x48
    TESWeather* pLastWeather;                   // +0x50
    TESWeather* pDefaultWeather;                // +0x58
    TESWeather* pOverrideWeather;               // +0x60
    TESRegion* pCurrentRegion;                  // +0x68
    Atmosphere* pAtmosphere;                    // +0x70
    Stars* pStars;                              // +0x78
    Sun* pSun;                                  // +0x80
    Clouds* pClouds;                            // +0x88
    Moon* pMasser;                              // +0x90
    Moon* pSecunda;                             // +0x98
    Precipitation* pPrecip;                     // +0xa0
    NiColor SkyColor[19];                       // +0xa8
    NiColor PrevSkyColorA[19];                  // +0x18c
    NiColor PrevDirAmbColorsA[3][2];            // +0x270
    NiColorA PrevSpecTintFres;                  // +0x2b8
    TESImageSpace* pPrevImageSpace;             // +0x2c8
    float fPrevFogDistancesA[8];                // +0x2d0
    float fPrevFogHeight;                       // +0x2f0
    float fPrevFogPower;                        // +0x2f4
    float fPrevFogClamp;                        // +0x2f8
    float fPrevFogHighDensityScale;             // +0x2fc
    float fLastExtWetness;                      // +0x300
    NiColor WaterFogColor;                      // +0x304
    NiColor SunSpecularColor;                   // +0x310
    float fWindSpeed;                           // +0x31c
    float fWindAngle;                           // +0x320
    float fWindTurbulence;                      // +0x324
    float fFogDistances[8];                     // +0x328
    float fFogHeight;                           // +0x348
    float fFogPower;                            // +0x34c
    float fFogClamp;                            // +0x350
    float fFogHighDensityScale;                 // +0x354
};

// src: PC_PDB_2019 0x140653a20
void Sky::GetFogValuesFromTemplate(BGSLightingTemplate* apTemplate, float& afFogNear, float& afFogFar,
                                   float& afFogHeightMid, float& afFogHeightRange, float& afFogFarHeightMid,
                                   float& afFogFarHeightRange, float& afFogPower, float& afFogClamp,
                                   float& afFogHighDensityScale)
{
    if (apTemplate)
    {
        afFogNear = BGSLightingTemplate_GetDataFogNearPlane(apTemplate);
        afFogFar = BGSLightingTemplate_GetDataFogFarPlane(apTemplate);
        afFogHeightMid = BGSLightingTemplate_GetDataFogHeightMid(apTemplate);
        afFogHeightRange = BGSLightingTemplate_GetDataFogHeightRange(apTemplate);
        afFogFarHeightMid = BGSLightingTemplate_GetDataFogFarHeightMid(apTemplate);
        afFogFarHeightRange = BGSLightingTemplate_GetDataFogFarHeightRange(apTemplate);
        afFogPower = BGSLightingTemplate_GetDataFogPower(apTemplate);
        afFogClamp = BGSLightingTemplate_GetDataFogClamp(apTemplate);
        afFogHighDensityScale = BGSLightingTemplate_GetDataFogHighDensityScale(apTemplate);
    }
    else if (TESObjectCELL* pInteriorCell = tes_2->GetInteriorCell())
    {
        afFogNear = pInteriorCell->GetDataFogNearPlane();
        afFogFar = tes_2->GetInteriorCell()->GetDataFogFarPlane();
        afFogHeightMid = tes_2->GetInteriorCell()->GetDataFogHeightMid();
        afFogHeightRange = tes_2->GetInteriorCell()->GetDataFogHeightRange();
        afFogFarHeightMid = tes_2->GetInteriorCell()->GetDataFogFarHeightMid();
        afFogFarHeightRange = tes_2->GetInteriorCell()->GetDataFogFarHeightRange();
        afFogPower = tes_2->GetInteriorCell()->GetDataFogPower();
        afFogClamp = tes_2->GetInteriorCell()->GetDataFogClamp();
        afFogHighDensityScale = tes_2->GetInteriorCell()->GetDataFogHighDensityScale();
    }
    else if (pExtLightingOverride)
    {
        afFogNear = BGSLightingTemplate_GetDataFogNearPlane(pExtLightingOverride);
        afFogFar = BGSLightingTemplate_GetDataFogFarPlane(pExtLightingOverride);
        afFogHeightMid = BGSLightingTemplate_GetDataFogHeightMid(pExtLightingOverride);
        afFogHeightRange = BGSLightingTemplate_GetDataFogHeightRange(pExtLightingOverride);
        afFogFarHeightMid = BGSLightingTemplate_GetDataFogFarHeightMid(pExtLightingOverride);
        afFogFarHeightRange = BGSLightingTemplate_GetDataFogFarHeightRange(pExtLightingOverride);
        afFogPower = BGSLightingTemplate_GetDataFogPower(pExtLightingOverride);
        afFogClamp = BGSLightingTemplate_GetDataFogClamp(pExtLightingOverride);
        afFogHighDensityScale = BGSLightingTemplate_GetDataFogHighDensityScale(pExtLightingOverride);
    }
    else
    {
        float* pFogDistances = GetInstance()->fFogDistances;
        afFogNear = pFogDistances[0];
        afFogFar = pFogDistances[1];
        afFogHeightMid = pFogDistances[4];
        afFogHeightRange = pFogDistances[5];
        afFogFarHeightMid = pFogDistances[6];
        afFogFarHeightRange = pFogDistances[7];
        afFogPower = GetInstance()->fFogPower;
        afFogClamp = GetInstance()->fFogClamp;
        afFogHighDensityScale = GetInstance()->fFogHighDensityScale;
    }

    if (!(afFogFar > 0.0f) || afFogFar > 163840.0f)
        afFogFar = 163840.0f;
    if (!(afFogNear > 0.0f) || afFogNear > afFogFar)
        afFogNear = afFogFar * 0.17000002f;
}
}   // namespace ns_Sky_GetFogValuesFromTemplate

// @f4 0x140653d40
namespace ns_Sky_GetDirectionalAmbientColorsFromTemplate {
struct AmbientColor {
    float red, green, blue;
    void setPacked(unsigned packed) {
        red = (unsigned char)packed * (1.0f / 255.0f);
        green = (unsigned char)((unsigned short)packed >> 8) * (1.0f / 255.0f);
        blue = (unsigned char)(packed >> 16) * (1.0f / 255.0f);
    }
    AmbientColor& operator-=(const AmbientColor& other) {
        red -= other.red;
        green -= other.green;
        blue -= other.blue;
        return *this;
    }
    AmbientColor& operator+=(const AmbientColor& other) {
        red += other.red;
        green += other.green;
        blue += other.blue;
        return *this;
    }
    AmbientColor& operator*=(float factor) {
        red *= factor;
        green *= factor;
        blue *= factor;
        return *this;
    }
    AmbientColor operator-(const AmbientColor& other) const {
        AmbientColor result = *this;
        result -= other;
        return result;
    }
    AmbientColor operator*(float factor) const {
        AmbientColor result = *this;
        result *= factor;
        return result;
    }
    AmbientColor operator+(const AmbientColor& other) const {
        AmbientColor result = *this;
        result += other;
        return result;
    }
};

struct LightingTemplate;
struct Cell;
extern unsigned BGSLightingTemplate_GetDataDirectionalAmbientColor(LightingTemplate*, int channel);
extern float BGSLightingTemplate_GetDataAmbientFresnel(LightingTemplate*);
extern unsigned TESObjectCELL_GetDataDirectionalAmbientColor(Cell*, int channel);
extern float TESObjectCELL_GetDataAmbientFresnel(Cell*);

struct Scene {
    char sceneState[0x58];
    Cell* cell;
};
extern Scene* tes_2;

struct AmbientPalette {
    AmbientColor directional[3][2];
    AmbientColor specular;
    float power;
};
struct LightingState {
    char sceneLinks[0x28];
    LightingTemplate* lighting;
    char lightSettings[0x240];
    AmbientPalette previous;
    char transitionState[0xcc];
    unsigned flags;
    char ambientSettings[0x20];
    AmbientPalette current;

    bool usesPrevious() const { return (flags >> 23) & 1; }
    void readPower(float& out, LightingTemplate* source) const {
        if (source) out = BGSLightingTemplate_GetDataAmbientFresnel(source);
        else if (lighting) out = BGSLightingTemplate_GetDataAmbientFresnel(lighting);
        else if (tes_2->cell) out = TESObjectCELL_GetDataAmbientFresnel(tes_2->cell);
    }
};
void Sky_GetDirectionalAmbientColorsFromTemplate(LightingState* state, LightingTemplate* current,
                   LightingTemplate* previous, float blend, AmbientColor directions[][2],
                   AmbientColor& specular, float& power)
{
    for (unsigned channel = 0; channel < 7; ++channel) {
        unsigned axis = channel >> 1;
        unsigned side = channel & 1;
        unsigned isSpecular = channel == 6;
        AmbientColor& output = isSpecular ? specular : directions[axis][side];
        const AmbientColor& fallback = isSpecular ? state->current.specular : state->current.directional[axis][side];
        if (!current && !state->lighting && !tes_2->cell)
            output = fallback;
        else {
            unsigned packed = 0;
            if (current) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(current, channel);
            else if (state->lighting) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(state->lighting, channel);
            else if (tes_2->cell) packed = TESObjectCELL_GetDataDirectionalAmbientColor(tes_2->cell, channel);
            output.setPacked(packed);
        }
        if (blend > 0 && (previous || tes_2->cell || state->usesPrevious())) {
            AmbientColor start;
            unsigned packed = 0;
            if (!(previous || tes_2->cell || state->usesPrevious()))
                start = fallback;
            else if (state->usesPrevious()) {
                if (channel == 6) start = state->previous.specular;
                else start = state->previous.directional[axis][side];
            } else {
                if (previous) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(previous, channel);
                else if (state->lighting) packed = BGSLightingTemplate_GetDataDirectionalAmbientColor(state->lighting, channel);
                else if (tes_2->cell) packed = TESObjectCELL_GetDataDirectionalAmbientColor(tes_2->cell, channel);
                start.setPacked(packed);
            }
            output = start + (output - start) * blend;
        }
    }
    power = 1.0f;
    if (!current && !state->lighting && !tes_2->cell)
        power = state->current.power;
    else
        state->readPower(power, current);
    if (blend > 0 && (previous || tes_2->cell || state->usesPrevious())) {
        float start = 1.0f;
        if (!(previous || tes_2->cell || state->usesPrevious()))
            start = state->current.power;
        else if (state->usesPrevious())
            start = state->previous.power;
        else
            state->readPower(start, previous);
        power = (power - start) * blend + start;
    }
}
}   // namespace ns_Sky_GetDirectionalAmbientColorsFromTemplate

// @f4 0x140654160
namespace ns_Sky_GetRegionForWeather {
uint64_t TESObjectCELL_GetSkyRegion(uint64_t);

extern uint64_t tes_2;
extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerRegionState;

uint64_t Sky_GetRegionForWeather()
{
    const uint64_t value1 = tes_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    if (value2 == 0) {
        const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x48);
        return value4;
    }
    const uint64_t callResult1 = TESObjectCELL_GetSkyRegion(value2);
    if (callResult1 != 0) {
        return callResult1;
    }
    const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    return value5;
}
}   // namespace ns_Sky_GetRegionForWeather

// @f4 0x1406541a0
namespace ns_Sky_UnloadAllTextures {
struct Controller;
struct Channel;
struct Mixer;
struct Output;

// Object owning a set of sub-systems that are each shut down when present.
struct SubsystemOwner
{
    uint8_t header[0x78];
    Output* output;      // 0x78
    Mixer* mixer;        // 0x80
    Controller* controller;  // 0x88
    Channel* primary;    // 0x90
    Channel* secondary;  // 0x98

    void Sky_UnloadAllTextures();
};

void Clouds_RemoveTextures(Controller* controller);
void Clouds_ClearTransTextures(Controller* controller);
void Moon_RemoveTextures(Channel* channel);
void Sun_RemoveTextures(Mixer* mixer);
void Stars_UnloadGeometry(Output* output);

// Shuts down each present sub-system in turn.
void SubsystemOwner::Sky_UnloadAllTextures()
{
    if (controller)
    {
        Clouds_RemoveTextures(controller);
        Clouds_ClearTransTextures(controller);
    }
    if (primary)
        Moon_RemoveTextures(primary);
    if (secondary)
        Moon_RemoveTextures(secondary);
    if (mixer)
        Sun_RemoveTextures(mixer);
    if (output)
        Stars_UnloadGeometry(output);
}
}   // namespace ns_Sky_UnloadAllTextures

// @f4 0x140654800
namespace ns_Sky_ActivateWeatherSounds {
extern unsigned char bPrecipitation_uValue_str[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char SkySound_ucThunderCount[];
__int64 BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(__int64, __int64, __int64, float, int, __int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);

void Sky_ActivateWeatherSounds(__int64 a0, __int64 a1)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    unsigned int v1016;
    unsigned char v1004; __int64 v1004s;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    struct S_v_lh1 { int f0; unsigned short f4; } v_lh1;

    __int64 v1025;
    float v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1066;
    __int64 v1067;
    unsigned int v1068;
    unsigned int v1069;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    __int64 v1088;
    unsigned int v1102;
    __int64 v1103;
    unsigned int v1104;
    unsigned int v1105;
    __int64 v1110;
    __int64 v1119;
    __int64 v1120;
    if ((__int64)(a1) != (__int64)0) {
        v1009 = (__int64)((__int64)(a1) + (__int64)3528);
        v1010 = (__int64)((__int64)(a1));
        v1011 = (__int64)((__int64)(a0));
        if (v1009 != (__int64)0) {
            v1012 = (unsigned int)((unsigned int)0);
            LocalL:;
            v1013 = (__int64)(*(__int64*)((char*)(v1009)));
            if (v1013 != (__int64)0) {
                v1014 = (__int64)(*(__int64*)((char*)(v1013)));
                if (v1014 != (__int64)0) {
                    v1015 = (unsigned int)(*(int*)((char*)(v1013) + 8));
                    v1016 = (unsigned int)(*(int*)((char*)(v1014) + 20));
                    if (v1015 == (unsigned int)1) {
                        if ((unsigned char)(*(unsigned char*)bPrecipitation_uValue_str) == (unsigned char)(v1012)) {
                            std::atomic_signal_fence(std::memory_order_seq_cst); v1004 = (unsigned char)((unsigned char)0);
                            goto LCopy;
                        }
                    }
                    v1004 = (unsigned char)((unsigned char)1);
                    LCopy:;
                    if ((__int64)(v1004) & 1) { v1017 = (__int64)(*(__int64*)((char*)(v1011) + 880)); } else { v1017 = (__int64)(*(__int64*)((char*)(v1011) + 880)); }
                    if ((unsigned char)(v1004) != (unsigned char)0) {
                        LType:;
                        if (v1017 != (__int64)0) {
                            v1018 = (__int64)(*(__int64*)((char*)(v1017)));
                            if (v1018 != (__int64)0) {
                                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 16));
                                if (v1019 != (__int64)0) {
                                    v1020 = (unsigned int)(*(int*)((char*)(v1019) + 20));
                                } else {
                                    v1020 = (unsigned int)((unsigned int)(v1012));
                                }
                                if (v1020 == v1016) {
                                    if ((__int64)*(__int64*)((char*)(v1018) + 8) == v1010) {
                                        if ((int)*(int*)((char*)(v1018) + 24) == (int)(v1015)) {
                                            std::atomic_signal_fence(std::memory_order_seq_cst); v1004 = (unsigned char)((unsigned char)0);
                                            goto L1406548bb;
                                        }
                                    }
                                }
                                v1004 = (unsigned char)((unsigned char)1);
                                L1406548bb:;
                                v1017 = (__int64)(*(__int64*)((char*)(v1017) + 8));
                                if ((unsigned char)(v1004) != (unsigned char)0) goto LType;
                                goto L1406549d2;
                            }
                        }
                        if ((unsigned char)(v1004) != (unsigned char)0) {
                            v_lh1.f0 = (int)((int)(-1));
                            v_lh1.f4 = (unsigned short)((unsigned short)(v1012));
                            v1025 = (__int64)BSAudioManager_QInstance();
                            v1034 = (float)((float)0);
                            v1035 = (__int64)(v1014 + (__int64)32);
                            v1036 = (__int64)((__int64)&v_lh1);
                            v1037 = (__int64)(v1025);
                            BSAudioManager_GetSoundHandle((__int64)(v1037), (__int64)(v1036), (__int64)(v1035), (float)(v1034), (int)((int)(v1012)), (__int64)(v1012));
                            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                                v1051 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                                v1052 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                                MemoryManager_UpdateInitState((__int64)(v1052), (__int64)(v1051));
                            }
                            v1066 = (unsigned int)((unsigned int)0);
                            v1067 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                            v1068 = (unsigned int)((unsigned int)0);
                            v1069 = (unsigned int)(v1066 + (unsigned int)32);
                            v1004s = (__int64)MemoryManager_Allocate((__int64)(v1067), (int)((int)(v1069)), (int)((int)(v1068)), (int)((int)(v1066)));
                            v1082 = (__int64)(v1004s);
                            if (v1004s != (__int64)0) {
                                v1083 = (__int64)(*(__int64*)((char*)(v1013)));
                                std::atomic_signal_fence(std::memory_order_seq_cst); v1084 = (unsigned int)(*(int*)((char*)(v1013) + 8));
                                v1085 = (__int64)((*(__int64*)&v_lh1));
                                std::atomic_signal_fence(std::memory_order_seq_cst); *(__int64*)((char*)(v1004s)) = (__int64)(v1085);
                                *(__int64*)((char*)(v1004s) + 16) = (__int64)(v1083);
                                *(int*)((char*)(v1004s) + 24) = (int)(v1084);
                                *(__int64*)((char*)(v1004s) + 8) = (__int64)(v1010);
                                *(int*)((char*)(v1004s) + 28) = (int)((unsigned int)(v1012));
                            } else {
                                v1082 = (__int64)(v1012);
                            }
                            v1086 = (__int64)(*(__int64*)((char*)(v1011) + 880));
                            if (v1082 != (__int64)0) {
                                if ((__int64)*(__int64*)((char*)(v1086)) != v1012) {
                                    if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                                        v1087 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                                        v1088 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                                        MemoryManager_UpdateInitState((__int64)(v1088), (__int64)(v1087));
                                    }
                                    v1102 = (unsigned int)((unsigned int)0);
                                    v1103 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                                    v1104 = (unsigned int)((unsigned int)0);
                                    v1105 = (unsigned int)(v1102 + (unsigned int)16);
                                    v1110 = (__int64)MemoryManager_Allocate((__int64)(v1103), (int)((int)(v1105)), (int)((int)(v1104)), (int)((int)(v1102)));
                                    v1119 = (__int64)(v1110);
                                    if (v1110 != (__int64)0) {
                                        v1120 = (__int64)(*(__int64*)((char*)(v1086)));
                                        *(__int64*)((char*)(v1110) + 8) = (__int64)(v1012);
                                        *(__int64*)((char*)(v1110)) = (__int64)(v1120);
                                    } else {
                                        v1119 = (__int64)(v1012);
                                    }
                                    v1004s = (__int64)(*(__int64*)((char*)(v1086) + 8));
                                    *(__int64*)((char*)(v1119) + 8) = (__int64)(v1004s);
                                    *(__int64*)((char*)(v1086) + 8) = (__int64)(v1119);
                                }
                                *(__int64*)((char*)(v1086)) = (__int64)(v1082);
                            }
                            if ((int)*(int*)((char*)(v1013) + 8) == (int)3) {
                                *(unsigned char*)SkySound_ucThunderCount = (unsigned char)((unsigned char)(*(unsigned char*)SkySound_ucThunderCount) + (unsigned char)1);
                            }
                        }
                    }
                }
                L1406549d2:;
                v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
                if (v1009 != (__int64)0) goto LocalL;
            }
        }
    }
    return;
}
}   // namespace ns_Sky_ActivateWeatherSounds

// @f4 0x140654a10
namespace ns_Sky_StopPlayingAllWeatherSounds {
// Applies the node's record.  src: reasoned name
extern "C" void BSSoundHandle_Stop(void* aRecord);

// A list node.  src: reasoned name
struct Node
{
    void* m_pFirst;   // 0x00
    Node* m_pNext;    // 0x08
};

// The object holding the list.  src: reasoned name
struct Self
{
    char pad000[0x370];
    Node* m_pList;  // 0x370
};

// Applies every record in the list, stopping at the first empty node.
// src: reasoned name
void Sky_StopPlayingAllWeatherSounds(Self* self)
{
    Node* node = self->m_pList;
    while (node != NULL)
    {
        if (node->m_pFirst == NULL)
            break;
        BSSoundHandle_Stop(node->m_pFirst);
        node = node->m_pNext;
    }
}
}   // namespace ns_Sky_StopPlayingAllWeatherSounds

// @f4 0x140654a90
namespace ns_Sky_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

class TESClimate : public TESForm
{
};

class TESWeather : public TESForm
{
};

class TESRegion : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (NiColor)
struct NiColor
{
    float r, g, b;
};

// src: RTTI (ReferenceEffect)
class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48
};

// src: symbol map (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::SKY_MODE)
    enum SKY_MODE
    {
    };

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad00[0x40];
    TESClimate* pCurrentClimate;        // 40
    TESWeather* pCurrentWeather;        // 48
    TESWeather* pLastWeather;           // 50
    TESWeather* pDefaultWeather;        // 58
    TESWeather* pOverrideWeather;       // 60
    TESRegion* pCurrentRegion;          // 68
    uint8_t pad70[0x304 - 0x70];
    NiColor WaterFogColor;              // 304
    uint8_t pad310[0x348 - 0x310];
    float fFogHeight;                   // 348
    float fFogPower;                    // 34c
    uint8_t pad350[0x358 - 0x350];
    float fCurrentGameHour;             // 358
    float fLastWeatherUpdate;           // 35c
    float fCurrentWeatherPct;           // 360
    uint8_t pad364[0x36c - 0x364];
    SKY_MODE eMode;                     // 36c
    uint8_t pad370[0x390 - 0x370];
    float fAccelBeginPct;               // 390
    uint32_t uiFlags;                   // 394
    uint8_t pad398[0x420 - 0x398];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;    // 420
    NiPointer<ReferenceEffect> spLastReferenceEffect;       // 428
    uint8_t pad430[0x480 - 0x430];
};

// src: PC_PDB_2019 0x140654a90
void Sky::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(pCurrentClimate, 0);
    apSaveGameBuffer->SaveFormID(pCurrentWeather, 0);
    apSaveGameBuffer->SaveFormID(pLastWeather, 0);
    apSaveGameBuffer->SaveFormID(pDefaultWeather, 0);
    apSaveGameBuffer->SaveFormID(pOverrideWeather, 0);
    apSaveGameBuffer->SaveFormID(pCurrentRegion, 0);
    apSaveGameBuffer->Write(fCurrentGameHour);
    apSaveGameBuffer->Write(fLastWeatherUpdate);
    apSaveGameBuffer->Write(fCurrentWeatherPct);
    apSaveGameBuffer->Write(uiFlags);
    apSaveGameBuffer->Write(fAccelBeginPct);
    apSaveGameBuffer->Write(WaterFogColor.r);
    apSaveGameBuffer->Write(WaterFogColor.g);
    apSaveGameBuffer->Write(WaterFogColor.b);
    apSaveGameBuffer->Write(fFogHeight);
    apSaveGameBuffer->Write(fFogPower);
    apSaveGameBuffer->SaveDataEndian(&eMode, 4, 4, 0);
    uint8_t ucwhich = 0;
    if (spCurrentReferenceEffect)
        ucwhich = 1;
    if (spLastReferenceEffect)
        ucwhich |= 2;
    apSaveGameBuffer->Write(ucwhich);
    if (spCurrentReferenceEffect)
        spCurrentReferenceEffect->SaveGame(apSaveGameBuffer);
    if (spLastReferenceEffect)
        spLastReferenceEffect->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_Sky_SaveGame

// @f4 0x140654d70
namespace ns_Sky_LoadGame {
class TESClimate : public TESForm
{
};

class TESWeather : public TESForm
{
};

class TESRegion : public TESForm
{
};

struct BGSLoadGameBuffer;

struct BGSSaveLoadGame
{
    char header[0x360];
    uint32_t flags;

    bool GetPlayerLocationInvalid() const { return (flags >> 6) & 1; }
};

struct ReferenceEffect
{
    virtual ~ReferenceEffect();
    virtual void DeleteThis();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void vfunc_70();
    virtual void vfunc_78();
    virtual void vfunc_80();
    virtual void vfunc_88();
    virtual void vfunc_90();
    virtual void vfunc_98();
    virtual void vfunc_a0();
    virtual void vfunc_a8();
    virtual void vfunc_b0();
    virtual void vfunc_b8();
    virtual void vfunc_c0();
    virtual void vfunc_c8();
    virtual void vfunc_d0();
    virtual void vfunc_d8();
    virtual void vfunc_e0();
    virtual void vfunc_e8();
    virtual void vfunc_f0();
    virtual void vfunc_f8();
    virtual void vfunc_100();
    virtual void vfunc_108();
    virtual void vfunc_110();
    virtual void vfunc_118();
    virtual void vfunc_120();
    virtual void vfunc_128();
    virtual void vfunc_130();
    virtual void vfunc_138();
    virtual void vfunc_140();
    virtual void vfunc_148();
    virtual void vfunc_150();
    virtual void vfunc_158();
    virtual void vfunc_160();
    virtual void vfunc_168();
    virtual void vfunc_170();
    virtual void vfunc_178();
    virtual void vfunc_180();
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
        {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct EffectTarget
{
    char data[0x10];
};

extern BGSSaveLoadGame* pSaveLoadGame;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer* buffer, uint32_t* formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
ReferenceEffect* ModelReferenceEffect_ctor_ReferenceEffectController(void* memory, EffectTarget* owner);

inline void AssignEffect(ReferenceEffect*& slot, ReferenceEffect* effect)
{
    ReferenceEffect* previous = slot;
    if (previous != effect)
    {
        if (effect)
        {
            effect->IncRefCount();
        }
        slot = effect;
        if (previous)
        {
            previous->DecRefCount();
        }
    }
}

struct Sky
{
    char header[0x40];
    TESClimate* currentClimate;
    TESWeather* currentWeather;
    TESWeather* lastWeather;
    TESWeather* defaultWeather;
    TESWeather* overrideWeather;
    TESRegion* currentRegion;
    char body[0x304 - 0x70];
    float field_304;
    float field_308;
    float field_30c;
    char body2[0x348 - 0x310];
    float field_348;
    float field_34c;
    char body3[0x358 - 0x350];
    float currentGameHour;
    float lastWeatherUpdate;
    float currentWeatherPct;
    char body4[0x36c - 0x364];
    uint32_t field_36c;
    char body5[0x390 - 0x370];
    float field_390;
    float field_394;
    char body6[0x420 - 0x398];
    ReferenceEffect* firstEffect;
    ReferenceEffect* secondEffect;
    EffectTarget effectOwner;

    void LoadGame(BGSLoadGameBuffer* buffer);
};

// src: New Vegas twin (Sky::LoadGame)
void Sky::LoadGame(BGSLoadGameBuffer* buffer)
{
    if (pSaveLoadGame->GetPlayerLocationInvalid())
    {
        return;
    }

    uint32_t climateID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &climateID);
    currentClimate = dynamic_cast<TESClimate*>(TESForm_GetFormByNumericID(climateID));
    uint32_t currentWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &currentWeatherID);
    currentWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(currentWeatherID));
    uint32_t lastWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &lastWeatherID);
    lastWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(lastWeatherID));
    uint32_t defaultWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &defaultWeatherID);
    defaultWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(defaultWeatherID));
    uint32_t overrideWeatherID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &overrideWeatherID);
    overrideWeather = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(overrideWeatherID));
    uint32_t regionID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &regionID);
    currentRegion = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(regionID));

    BGSLoadGameBuffer_LoadDataEndian(buffer, &currentGameHour, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &lastWeatherUpdate, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &currentWeatherPct, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_394, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_390, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_304, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_308, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_30c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_348, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_34c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field_36c, 4, 4);

    uint8_t effectFlags;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &effectFlags, 1, 1);

    if (effectFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
        ReferenceEffect* effect = memory ? ModelReferenceEffect_ctor_ReferenceEffectController(memory, &effectOwner) : 0;
        AssignEffect(firstEffect, effect);
        firstEffect->LoadGame(buffer);
    }
    if (effectFlags & 2)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
        ReferenceEffect* effect = memory ? ModelReferenceEffect_ctor_ReferenceEffectController(memory, &effectOwner) : 0;
        AssignEffect(secondEffect, effect);
        secondEffect->LoadGame(buffer);
    }
}
}   // namespace ns_Sky_LoadGame

// @f4 0x140655180
namespace ns_Sky_FinishLoadGame {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
    uint8_t pad58[0x30];
    Object4* m88;
    uint8_t pad90[0x2dc];
    int m36c;
    uint8_t pad370[0x24];
    int m394;
    uint8_t pad398[0x88];
    Object2* m420;
    Object3* m428;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object4
{
    uint8_t pad0[0x512];
    unsigned char m512;
};

extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void* Clouds_SetBaseTexturesFromWeather(void*, void*);
void Sky_Update(void*, float);
void* ProcessLists_AddTempEffect(void*, void*);

void Sky_FinishLoadGame(Object* apArg1, void* apArg2)
{
    if (apArg1->m420 != 0)
    {
        apArg1->m420->vf50(apArg2);
        ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apArg1->m420);
    }
    if (apArg1->m428 != 0)
    {
        apArg1->m428->vf50(apArg2);
        ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apArg1->m428);
    }
    if (apArg1->m88 != 0)
    {
        if (((unsigned int)(apArg1->m36c - 2)) <= 1)
        {
            apArg1->m88->m512 = 1;
            void* weather = apArg1->m50;
            if (weather != 0 || (weather = apArg1->m48) != 0)
            {
                Clouds_SetBaseTexturesFromWeather(apArg1->m88, weather);
            }
        }
    }
    apArg1->m394 &= -0x400001;
    Sky_Update(apArg1, 0.0f);
}
}   // namespace ns_Sky_FinishLoadGame

// @f4 0x140655250
namespace ns_Sky_Revert {
void Sky_ResetWeather(void*);
void Sky_ClearSavedWeatherState(void*);

void Sky_Revert(void* apArg1)
{
    Sky_ResetWeather(apArg1);
    Sky_ClearSavedWeatherState(apArg1);
}
}   // namespace ns_Sky_Revert

// @f4 0x140655540
namespace ns_Sky_RemoveReferenceEffect {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x140655540 (declaration types; members are read and written at byte offsets)

extern uint64_t Sky_pInstance;

struct Vol_420_uint64_t
{
    uint8_t pad0[0x420];
    uint64_t volatile f;
};

struct Vol_428_uint64_t
{
    uint8_t pad0[0x428];
    uint64_t volatile f;
};

void Sky_RemoveReferenceEffect(uint8_t* a0)
{
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = Sky_pInstance;
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x420) == (uint64_t)a0)) {
            t1 = ((Vol_420_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
            if ((t1 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x420) = (uint64_t)0;
                r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                if ((r2 == 0)) {
                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        } else {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x428);
            if ((t3 == (uint64_t)a0)) {
                t4 = ((Vol_428_uint64_t*)((uint8_t*)(uint8_t*)t0))->f;
                if ((t4 != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x428) = (uint64_t)0;
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
                        return;
                    } else {
                        return;
                    }
                } else {
                    return;
                }
            } else {
                return;
            }
        }
    } else {
        return;
    }
}
}   // namespace ns_Sky_RemoveReferenceEffect

// @f4 0x1406555b0
namespace ns_Sky_GetCurrentEffectArt {
// The singleton that starts the chain.  src: reasoned name
struct WorldRoot {
    uint8_t pad000[0x48];
    void* m_pField48;           // 0x48
};

// The middle object of the chain.  src: reasoned name
struct WorldMiddle {
    uint8_t pad000[0xfc0];
    void* m_pFieldFC0;          // 0xfc0
};

// The object whose payload is returned.  src: reasoned name
struct WorldLeaf {
    uint8_t pad000[0x20];
    void* m_pField20;           // 0x20
};

// The global root of the chain.  src: reasoned name
extern "C" WorldRoot* Sky_pInstance;

// Returns the leaf payload through the world chain, or null.  src: reasoned name
void* Sky_GetCurrentEffectArt()
{
    WorldRoot* root = Sky_pInstance;
    if (!root)
        return 0;

    WorldMiddle* middle = (WorldMiddle*)root->m_pField48;
    if (!middle)
        return 0;

    WorldLeaf* leaf = (WorldLeaf*)middle->m_pFieldFC0;
    return leaf ? leaf->m_pField20 : 0;
}
}   // namespace ns_Sky_GetCurrentEffectArt

// @f4 0x1406555e0
namespace ns_Sky_ReferenceEffectRotatesWithCamera {
struct Type;
struct Type1_48;
struct Type2_fc0;

struct Type
{
	char pad00[0x48];
	Type1_48* p48;
};

struct Type1_48
{
	char pad00[0xfc0];
	Type2_fc0* pfc0;
};

struct Type2_fc0
{
	char pad00[0x30];
	unsigned int u30;
};

extern Type* Sky_pInstance;

unsigned char Sky_ReferenceEffectRotatesWithCamera()
{
	Type* v0 = Sky_pInstance;
	if (v0)
	{
	Type1_48* v1 = v0->p48;
	if (v1)
	{
	Type2_fc0* v2 = v1->pfc0;
	if (v2)
	{
	unsigned int v3 = v2->u30 >> 2;
	if (((unsigned char)(v3) & 1))
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_Sky_ReferenceEffectRotatesWithCamera

// @f4 0x140655620
namespace ns_Sky_ClearReferenceEffects {
// src: PC_PDB_2019 0x140655620
// void Sky::ClearReferenceEffects() (Shared/Sky/Sky.cpp): detaches the current and the last reference effect from
// their controllers and lets go of them.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* old = m_pObject;
            m_pObject = apObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (ReferenceEffect, reduced)
class ReferenceEffect : public NiRefObject
{
public:
    char unk10[0x30 - 0x10];
    void* pController;   // 30
};

// src: PC_PDB_2019 (Sky, reduced)
class Sky
{
public:
    virtual ~Sky();

    void ClearReferenceEffects();

    char unk008[0x420 - 0x008];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;   // 420
    NiPointer<ReferenceEffect> spLastReferenceEffect;      // 428
};

void Sky::ClearReferenceEffects()
{
    if (spCurrentReferenceEffect) {
        spCurrentReferenceEffect->pController = 0;
        spCurrentReferenceEffect = 0;
    }
    if (spLastReferenceEffect) {
        spLastReferenceEffect->pController = 0;
        spLastReferenceEffect = 0;
    }
}
}   // namespace ns_Sky_ClearReferenceEffects

// @f4 0x1406556f0
namespace ns_Sky_StoreCloudTextures {
// A texture; its reference count sits at 0x08.  src: PC_PDB_2019 NiTexture (NiRefObject)
class NiTexture {
public:
    virtual ~NiTexture();

    uint32_t m_uiRefCount;
};

// The shader of a cloud layer.
struct Unknown_Shader {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    NiTexture* texture80;
    NiTexture* texture88;
};

// A cloud layer's geometry.  src: PC_PDB_2019 BSGeometry
class BSGeometry {
public:
    virtual ~BSGeometry();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    Unknown_Shader* shaderProperty;
};

// The cloud layers of the sky.  src: PC_PDB_2019 Clouds
class Clouds {
public:
    const void* const* vtable;
    void* pRoot;
    BSGeometry* spClouds[32];
    void* hTransTexture[32];
    NiTexture* spTransTexture[32];
    float pColors[96];
    float fAlpha[32];
    uint16_t usNumLayers;
    bool bForceUpdate;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<NiPointer<NiTexture>> on the heap allocator.
struct Unknown_TextureArray {
    void Add(NiTexture* apTexture)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            NiTexture** slot = static_cast<NiTexture**>(allocator.data) + index;
            if (slot) {
                *slot = apTexture;
                if (apTexture) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apTexture->m_uiRefCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The sky.  src: PC_PDB_2019 Sky
class Sky {
public:
    virtual ~Sky();

    void StoreCloudTextures();

    void* spRoot;
    void* spMoonsRoot;
    void* spAuroraRoot;
    void* hAurora3d;
    void* pExtLightingOverride;
    uint32_t hCurrentRoom;
    uint32_t hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    void* pCurrentClimate;
    void* pCurrentWeather;
    void* pLastWeather;
    void* pDefaultWeather;
    void* pOverrideWeather;
    void* pCurrentRegion;
    void* pAtmosphere;
    void* pStars;
    void* pSun;
    Clouds* pClouds;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    Unknown_TextureArray cloudTextures;
};

// Keeps a reference to both textures of every cloud layer.  src: PC_PDB_2019 0x1406556f0
void Sky::StoreCloudTextures()
{
    if (pClouds) {
        for (int i = 0; i < pClouds->usNumLayers; ++i) {
            Unknown_Shader* shader = pClouds->spClouds[i]->shaderProperty;
            cloudTextures.Add(shader->texture80);
            cloudTextures.Add(shader->texture88);
        }
    }
}
}   // namespace ns_Sky_StoreCloudTextures

// @f4 0x140655860
namespace ns_Sky_ClearStoredCloudTextures {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiTexture : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { T* p = m_pObject; if (p && AtomicDecrement(&p->m_uiRefCount) == 0) p->DeleteThis(); }
    void Clear() throw()
    {
        T* old = m_pObject;
        if (old) {
            m_pObject = 0;
            if (AtomicDecrement(&old->m_uiRefCount) == 0) old->DeleteThis();
        }
    }
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* Data() { return (T*)this->data; }
    void Clear()
    {
        if (this->data) {
            T* p = Data();
            uint32_t count = this->size;
            if (count) {
                uint64_t n = count;
                do {
                    p->~T();
                    p++;
                } while (--n);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class Sky {
public:
    void ClearStoredCloudTextures();

    char pad[0x438];
    BSTArrayT<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredCloudTexturesA;
};

// src: PC_PDB_2019 0x140655860
void Sky::ClearStoredCloudTextures()
{
    for (uint32_t i = 0; i < StoredCloudTexturesA.size; i++)
        StoredCloudTexturesA.Data()[i].Clear();
    StoredCloudTexturesA.Clear();
}
}   // namespace ns_Sky_ClearStoredCloudTextures

// @f4 0x140655920
namespace ns_Sky_PreloadWorldMapSkyTextures {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object whose count sits at 0x08.
struct Unknown_Object {
    const void* const* vtable;
    uint32_t refCount;
};

// A BSTArray of references to Unknown_Object on the heap allocator.
struct Unknown_Array {
    void Push(Unknown_Object* object)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Object*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Object** slot = static_cast<Unknown_Object**>(allocator.data) + index;
            if (slot) {
                *slot = object;
                if (object) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
                }
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The part of an entry that holds two objects.
struct Unknown_Data {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Unknown_Object* first;
    Unknown_Object* second;
};

// An entry of the owner.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    Unknown_Data* data;
};

// The owner of the entries: up to 160 entry pointers and their count.
struct Unknown_Owner {
    uint64_t unk00;
    uint64_t unk08;
    Unknown_Entry* entries[160];
    uint16_t count;
};

// The object returned by BSTSingletonImplicit_BGSDefaultObjectManager_QInstance.
struct Unknown_Globals {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    void* unk738;
};

// A singleton whose value at 0x48 is cleared.
struct Unknown_Singleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

Unknown_Globals* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
float Calendar_GetHour(void* object);
extern Unknown_Singleton* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;

class Unknown {
public:
    void Sky_PerformWeatherStateOp(uint32_t flag);
    void Sky_SetMode(uint32_t state);
    void Sky_ResetWeather();
    void Sky_Update(float value);
    void Sky_PreloadWorldMapSkyTextures();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    Unknown_Owner* owner;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    float unk358;
    float unk35c;
    float unk360;
    uint32_t unk364;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint32_t unk390;
    uint32_t flag0 : 1;
    uint32_t flag1 : 1;
    uint32_t flags : 30;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    Unknown_Array objects;
};

// Resets the state, then collects the two objects of every entry of the owner into the array at 0x450.
void Unknown::Sky_PreloadWorldMapSkyTextures()
{
    void* value = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->unk738;
    Sky_PerformWeatherStateOp(0);
    Sky_SetMode(3);
    Sky_ResetWeather();
    unk58 = value;
    unk48 = value;
    unk360 = 1.0f;
    unk60 = nullptr;
    unk50 = nullptr;
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState->unk48 = nullptr;
    float scale = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    unk358 = scale;
    unk35c = scale;
    flag1 = 1;
    flag0 = 0;
    Sky_Update(0.0f);
    if (owner) {
        for (int i = 0; i < owner->count; ++i) {
            Unknown_Data* data = owner->entries[i]->data;
            objects.Push(data->first);
            objects.Push(data->second);
        }
    }
    Sky_PerformWeatherStateOp(1);
}
}   // namespace ns_Sky_PreloadWorldMapSkyTextures

// @f4 0x140655b20
namespace ns_Sky_ClearWorldMapSkyTextures {
// addr: 0x140655b20
// src: PC_PDB_2019 0x140655b20
// src: public symbol name Sky::ClearWorldMapSkyTextures

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (lNewCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiTexture : public NiRefObject {};

template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear() {
        if (this->data) {
            const uint32_t uiCount = this->size;
            if (uiCount) {
                T* pItem = static_cast<T*>(this->data);
                for (uint64_t i = uiCount; i != 0; --i) {
                    pItem->~T();
                    ++pItem;
                }
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }
};

class LocalSky {
public:
    virtual ~LocalSky();

    void Sky_ClearWorldMapSkyTextures();

    void* pUnknown008[134];
    LocalBSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredCloudTexturesA;
    LocalBSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredWorldMapCloudTexturesA;
};

void LocalSky::Sky_ClearWorldMapSkyTextures() {
    for (uint32_t i = 0; i < StoredCloudTexturesA.size; ++i) {
        StoredWorldMapCloudTexturesA[i] = nullptr;
    }
    StoredWorldMapCloudTexturesA.Clear();
}
}   // namespace ns_Sky_ClearWorldMapSkyTextures

// @f4 0x140655be0
namespace ns_Sky_ClearSounds {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t SkySound_ucThunderCount;
void BSSoundHandle_Release(uint64_t, uint8_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSSimpleList_SkySound_dtor(uint64_t);

void Sky_ClearSounds(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t *destination2;
  int64_t value3;
  int64_t *destination4;

  destination4 = *(int64_t **)(argument1 + 0x370);
  if (destination4 != (int64_t *)0x0) {
    do {
      if (*destination4 == 0) break;
      BSSoundHandle_Release((uint64_t)(*destination4),(uint8_t)(1));
      value1 = *destination4;
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
      destination4 = (int64_t *)destination4[1];
    } while (destination4 != (int64_t *)0x0);
    destination2 = *(uint64_t **)(argument1 + 0x370);
    value1 = destination2[1];
    while (value1 != 0) {
      value1 = *(int64_t *)(destination2[1] + 8);
      *(uint64_t *)(destination2[1] + 8) = 0;
      value3 = destination2[1];
      if (value3 != 0) {
        BSSimpleList_SkySound_dtor((uint64_t)(value3));
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value3),(uint64_t)(0));
      }
      destination2[1] = value1;
    }
    *destination2 = 0;
    SkySound_ucThunderCount = 0;
    if (argument2 != '\0') {
      value1 = *(int64_t *)(argument1 + 0x370);
      if (value1 != 0) {
        BSSimpleList_SkySound_dtor((uint64_t)(value1));
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
      }
      *(uint64_t *)(argument1 + 0x370) = 0;
    }
  }
  return;
}
}   // namespace ns_Sky_ClearSounds

// @f4 0x140655e10
namespace ns_Sky_RemoveSkyStaticReference {
// Removes the first entry whose id matches the given one from the owner's entry list, moving the last entry
// into the gap.

struct Entry
{
    uint32_t id;
    uint32_t value;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class EntryOwner
{
public:
    void Sky_RemoveSkyStaticReference(const uint32_t* key);

    char       unknown_00[0x468];
    EntryArray entries;             // 0x468
};

void EntryOwner::Sky_RemoveSkyStaticReference(const uint32_t* key)
{
    EntryArray* arr = &entries;
    uint32_t size = arr->size;
    uint32_t found = (uint32_t)-1;
    uint32_t i = 0;
    if (size)
    {
        size_t off = 0;
        do
        {
            if (found != (uint32_t)-1)
                break;
            if (*(uint32_t*)((uint8_t*)entries.data + off) == *key)
                found = i;
            ++i;
            off += 8;
        } while (i < size);
    }
    if (found < entries.size)
    {
        uint32_t count = 1;
        uint32_t avail = size - found - 1;
        if (avail < count)
            count = avail;
        arr->MoveItems(entries.data, found, size - count, count, 8);
        --arr->size;
    }
}
}   // namespace ns_Sky_RemoveSkyStaticReference

// @f4 0x140655ec0
namespace ns_Sky_UpdateSkyStaticReferences {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData()
    {
        return static_cast<T*>(this->data);
    }

    T& operator[](uint32_t index)
    {
        return GetData()[index];
    }

    uint32_t GetSize() const
    {
        return this->size;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t tail = this->size - index - 1;
        uint32_t moved = tail < 1 ? tail : 1;
        this->MoveItems(this->data, index, this->size - moved, moved, sizeof(T));
        --this->size;
    }
};

class Sky {
public:
    class SkyStaticRefData {
    public:
        uint64_t data;
    };

    virtual ~Sky();

    uint8_t pad008[0x460];
    BSTArray<SkyStaticRefData, BSTArrayHeapAllocator> SkyStaticRefDataA;

    bool UpdateSkyStaticReference(SkyStaticRefData& refData);
    void UpdateSkyStaticReferences();
};

// src: PC_PDB_2019 0x140655ec0
void Sky::UpdateSkyStaticReferences()
{
    for (uint32_t i = 0; i < SkyStaticRefDataA.GetSize(); ++i) {
        SkyStaticRefData& refData = SkyStaticRefDataA[i];
        if (!UpdateSkyStaticReference(refData)) {
            SkyStaticRefDataA.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace ns_Sky_UpdateSkyStaticReferences

// @f4 0x140656550
namespace ns_Sky_lambda_d5c65057_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Sky_lambda_d5c65057_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_Sky_lambda_d5c65057_operator_call

// @f4 0x1406565d0
namespace ns_Sky_lambda_ebf81b65_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Sky_lambda_ebf81b65_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_Sky_lambda_ebf81b65_operator_call

// @f4 0x140656660
namespace ns_Sky_lambda_ffb074e8_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool Sky_lambda_ffb074e8_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Sky_lambda_ffb074e8_operator_call

// @f4 0x1406566b0
namespace ns_Sky_lambda_ffb074e8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Sky_lambda_ffb074e8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_Sky_lambda_ffb074e8_helper_func_cdecl

// @f4 0x140656730
namespace ns_Sky_lambda_d68f508c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Sky_lambda_d68f508c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_Sky_lambda_d68f508c_operator_call

// @f4 0x140656750
namespace ns_Sky_lambda_d68f508c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Sky_lambda_d68f508c_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_Sky_lambda_d68f508c_helper_func_cdecl

// @f4 0x1406567c0
namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Add_NiTexture {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Add_NiTexture(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Add_NiTexture

// @f4 0x140656830
namespace ns_BSTArray_Add_Sky {
// src: PC_PDB_2019 0x140656830

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

namespace Sky {
// A static reference the sky tracks.  src: PC_PDB_2019 (Sky::SkyStaticRefData, 8 bytes)
class SkyStaticRefData {
public:
    SkyStaticRefData(BSPointerHandle<TESObjectREFR> ahRef) : hRef(ahRef), bAttached(false) {}
    BSPointerHandle<TESObjectREFR> hRef;
    bool bAttached;
};
}

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    template <class P0>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0);
        }
    }
};

// Appends an element built in place from aP0; returns its index, or -1.  src: PC_PDB_2019 0x140656830
template <>
template <>
unsigned int BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR> >(BSPointerHandle<TESObjectREFR> aP0)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(Sky::SkyStaticRefData));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR> >(uiIndex, 1, aP0);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_Sky

// @f4 0x140656920
namespace ns_Find_Sky_SkyStaticRefData_ArrayEqualFunctor {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride8FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_Sky_SkyStaticRefData_ArrayEqualFunctor

// @f4 0x140656970
namespace ns_Find_Sky_SkyStaticRefData_BSPointerHandle {
struct Entry
{
    uint32_t key;       // 0x00
    uint32_t value;     // 0x04
};

struct Key
{
    uint32_t key;
};

struct EntryArray
{
    uint32_t Find(const Key* wanted) const;

    Entry* data;      // 0x00
    uint64_t capacity;          // 0x08
    uint32_t size;              // 0x10
};

uint32_t EntryArray::Find(const Key* wanted) const
{
    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && result == 0xFFFFFFFF; ++i)
    {
        if (data[i].key == wanted->key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Sky_SkyStaticRefData_BSPointerHandle

// @f4 0x1406569c0
namespace ns_BSTArray_ForEach_TESWeather {
class Item;

class Visitor
{
public:
    virtual uint32_t unknown000(Item* item);
};

class ItemArray
{
public:
    uint32_t BSTArray_ForEach_TESWeather(Visitor* visitor);

    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_TESWeather(Visitor* visitor)
{
    uint32_t result = 1;
    Item** begin = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (Item** element = begin; element != end; ++element)
    {
        result = visitor->unknown000(*element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESWeather

// @f4 0x140656a30
namespace ns_BSTScatterTableKernel_GetAt_Sky {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_Sky(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Sky

// @f4 0x140656aa0
namespace ns_BGSLoadGameBuffer_LoadFormID_TESClimate {
// src: RTTI
class TESClimate : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESClimate; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESClimate(Reader* reader, TESClimate** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESClimate*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESClimate

// @f4 0x140656b00
namespace ns_BGSLoadGameBuffer_LoadFormID_TESRegion {
// src: RTTI
class TESRegion : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESRegion; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESRegion(Reader* reader, TESRegion** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESRegion

// @f4 0x140656b60
namespace ns_BGSLoadGameBuffer_LoadFormID_TESWeather {
// src: RTTI
class TESWeather : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESWeather; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESWeather(Reader* reader, TESWeather** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESWeather*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESWeather

// @f4 0x140656c10
namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESRegion_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_ctor

// @f4 0x140656c30
namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_ctor

// @f4 0x140656c50
namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_ctor

// @f4 0x140656c90
namespace ns_PlayerRegionState_Data_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace PlayerRegionState {
// The regions the player is in.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Data {
public:
    Data();

    BSTArray regions;
    BSTArray sounds;
    void* weather;
    void* music;
    uint32_t count;
    uint32_t unknown44;
    bool changed;
    bool interior;
};

// src: modding community (Buffout 4 PDB)
Data::Data() : weather(0), music(0), count(0), changed(false), interior(false)
{
}
}
}   // namespace ns_PlayerRegionState_Data_ctor

// @f4 0x140656d30
namespace ns_TempLoadGameBuffer_ctor {
extern char TempLoadGameBuffer_vftable;

struct VtableObject {
    void* vtable;
};

void BGSLoadGameBuffer_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TempLoadGameBuffer_ctor(VtableObject* object)
{
    BGSLoadGameBuffer_ctor(object);
    object->vtable = &TempLoadGameBuffer_vftable;
    return object;
}
}   // namespace ns_TempLoadGameBuffer_ctor

// @f4 0x140656d60
namespace ns_BSSimpleList_ReferenceEffect_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_ReferenceEffect_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_ReferenceEffect_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_ReferenceEffect_dtor

// @f4 0x140656e00
namespace ns_BSSimpleList_SkySound_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_SkySound_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_SkySound_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_SkySound_dtor

// @f4 0x140656ea0
namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_dtor {
struct TESRegion;  // TESRegion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESRegion_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRegionPtrArray::BSTArray_TESRegion_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_dtor

// @f4 0x140656ee0
namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_dtor

// @f4 0x140656f50
namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_dtor {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Sky_SkyStaticRefDataArray::BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_dtor

// @f4 0x140656fb0
namespace ns_PlayerRegionState_Data_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct PlayerRegionState_Data_dtor_Array {
    ~PlayerRegionState_Data_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Two BSTArrays side by side.
struct PlayerRegionState_Data_dtor_ArrayPair {
    PlayerRegionState_Data_dtor_Array first;
    PlayerRegionState_Data_dtor_Array second;
};

void PlayerRegionState_Data_dtor(PlayerRegionState_Data_dtor_ArrayPair* pair)
{
    pair->second.~PlayerRegionState_Data_dtor_Array();
    pair->first.~PlayerRegionState_Data_dtor_Array();
}
}   // namespace ns_PlayerRegionState_Data_dtor

// @f4 0x140657030
namespace ns_NiPointer_ReferenceEffect_operator_assign_Sky {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_ReferenceEffect_operator_assign_Sky(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_ReferenceEffect_operator_assign_Sky

// @f4 0x140657070
namespace ns_NiPointer_ReferenceEffect_operator_assign_Sky_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_ReferenceEffect_operator_assign_Sky_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_ReferenceEffect_operator_assign_Sky_2

// @f4 0x140657200
namespace ns_SkyStaticFindFunctor_operator_call {
uint32_t SkyStaticFindFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x14);
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        if (!(value3 != value2)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
            return 0;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_SkyStaticFindFunctor_operator_call

// @f4 0x140657220
namespace ns_NiColor_operator_add_assign {
struct Vector3 { float x,y,z; Vector3& NiColor_operator_add_assign(const Vector3& other); };
Vector3& Vector3::NiColor_operator_add_assign(const Vector3& other) { x += other.x; y += other.y; z += other.z; return *this; }
}   // namespace ns_NiColor_operator_add_assign

// @f4 0x140657250
namespace ns_BSSimpleList_ReferenceEffect_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_ReferenceEffect_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_ReferenceEffect_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_ReferenceEffect_scalar_deleting_dtor(int flags)
{
    BSSimpleList_ReferenceEffect_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_ReferenceEffect_scalar_deleting_dtor

// @f4 0x1406572b0
namespace ns_BSSimpleList_SkySound_scalar_deleting_dtor {
struct Entry;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_SkySound_dtor(Entry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

Entry* BSSimpleList_SkySound_scalar_deleting_dtor(Entry* entry, uint32_t flags)
{
    BSSimpleList_SkySound_dtor(entry);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
    return entry;
}
}   // namespace ns_BSSimpleList_SkySound_scalar_deleting_dtor

// @f4 0x140657310
namespace ns_NiPointer_NiTexture_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_NiTexture_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_NiTexture_scalar_deleting_dtor

// @f4 0x140657380
namespace ns_Sky_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Sky_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Sky_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Sky_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Sky_scalar_deleting_dtor

// @f4 0x1406573e0
namespace ns_SkyEffectController_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void SkyEffectController_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SkyEffectController_scalar_deleting_dtor(void* object, uint32_t flags)
{
    SkyEffectController_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_SkyEffectController_scalar_deleting_dtor

// @f4 0x140657440
namespace ns_TempLoadGameBuffer_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSLoadGameBuffer_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TempLoadGameBuffer_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSLoadGameBuffer_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TempLoadGameBuffer_scalar_deleting_dtor

// @f4 0x1406574b0
namespace ns_BSSimpleList_SkySound_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_SkySound_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_SkySound_AddHead

// @f4 0x140657550
namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerNiTexture;  // NiPointer<NiTexture>

// BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator>
struct NiPointerNiTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiTexture>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140657590
namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_AddUninitialized {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Sky_SkyStaticRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Sky::SkyStaticRefData) */);
}
}   // namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406575d0
namespace ns_BGSSaveLoadBuffer_AllocateBuffer {
// Per-thread memory context id.
extern __declspec(thread) int etMemContextS;

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state) throw();
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned) throw();

// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    explicit MemoryContextScope(int context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int saved;
};

// Allocate `size` bytes from the global heap under memory context 0x58, into `*block`.
void BGSSaveLoadBuffer_AllocateBuffer(void** block, uint32_t size)
{
    MemoryContextScope context(0x58);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    *block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}
}   // namespace ns_BGSSaveLoadBuffer_AllocateBuffer

// @f4 0x140657660
namespace ns_BGSSaveLoadScrapBuffer_AllocateBuffer {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

// The container being allocated.
struct Self
{
    void* data;               // 0x00
    ScrapHeap* heap;          // 0x08
    uint32_t size;            // 0x10
};

extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" __declspec(thread) int32_t etMemContextS;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t align);

// Allocates the container's storage from the thread scrap heap.
struct ScrapGuard
{
    int32_t old;
    void Begin() { old = etMemContextS; etMemContextS = 0x58; }
    void End() { etMemContextS = old; }
};

extern "C" void BGSSaveLoadScrapBuffer_AllocateBuffer(Self* self, uint32_t size)
{
    self->size = size;
    ScrapGuard guard;
    guard.Begin();
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->GetThreadScrapHeap();
    self->heap = heap;
    self->data = ScrapHeap_Allocate(heap, size, 8);
    guard.End();
}
}   // namespace ns_BGSSaveLoadScrapBuffer_AllocateBuffer

// @f4 0x140657700
namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_Clear {
struct TESRegion;  // TESRegion

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRegionPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_Clear

// @f4 0x140657730
namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Clear {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_Clear

// @f4 0x1406577b0
namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_Clear {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Sky_SkyStaticRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_Clear

// @f4 0x140657800
namespace ns_Sky_ClearSavedWeatherState {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t holdBuffer;
extern uint32_t S26_Sky;
extern uint32_t uibufferSize;
extern void Sky_ClearStoredCloudTextures(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void Sky_ClearSavedWeatherState(uint64_t argument1)
{
  uint64_t value1;

  if ((S26_Sky & 1) == 0) {
    S26_Sky = S26_Sky | 1;
    holdBuffer = 0;
  }
  value1 = holdBuffer;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  holdBuffer = 0;
  uibufferSize = 0;
  Sky_ClearStoredCloudTextures((uint64_t)(argument1));
  return;
}
}   // namespace ns_Sky_ClearSavedWeatherState

// @f4 0x140657d60
namespace ns_BGSLoadGameBuffer_CopyBuffer {
struct Heap;

void ScrapHeap_Deallocate(Heap* heap, void* block);

struct Block
{
    void BGSSaveLoadScrapBuffer_AllocateBuffer(uint32_t size); // allocates
    void Free()
    {
        if (data)
        {
            ScrapHeap_Deallocate(heap, data);
            data = NULL;
            heap = NULL;
            capacity = 0;
        }
    }
    void Reserve(uint32_t size)
    {
        if (capacity < size)
        {
            Free();
            BGSSaveLoadScrapBuffer_AllocateBuffer(size);
        }
    }

    void*           data;     // 0x00
    Heap* heap;     // 0x08
    uint32_t        capacity; // 0x10
};

struct Buffer
{
    void BGSLoadGameBuffer_CopyBuffer(const void* source, uint32_t size);

    uint64_t        unk00;
    Block block;    // 0x08
    uint32_t        size;     // 0x20
    uint32_t        position; // 0x24
};

// Replaces the contents with a copy of the source bytes, reallocating when they do not fit, and rewinds.
void Buffer::BGSLoadGameBuffer_CopyBuffer(const void* source, uint32_t size)
{
    block.Reserve(size);
    memcpy_s(block.data, size, source, size);
    this->size = size;
    position = 0;
}
}   // namespace ns_BGSLoadGameBuffer_CopyBuffer

// @f4 0x140657df0
namespace ns_BGSSaveLoadBuffer_CopyBuffer {
struct BGSSaveLoadBuffer // src: PDB 1.10.155
{
    char *pBuffer;
};

void __fastcall BGSSaveLoadBuffer_AllocateBuffer(BGSSaveLoadBuffer *buf, unsigned int size); // src: PDB 1.10.155 AllocateBuffer

void __fastcall BGSSaveLoadBuffer_CopyBuffer(BGSSaveLoadBuffer *buf, const char *apBuffer, unsigned int auiSize) // src: PDB 1.10.155 CopyBuffer
{
    BGSSaveLoadBuffer_AllocateBuffer(buf, auiSize);
    memcpy_s(buf->pBuffer, auiSize, apBuffer, auiSize);
}
}   // namespace ns_BGSSaveLoadBuffer_CopyBuffer

// @f4 0x140657e40
namespace ns_BGSSaveLoadScrapBuffer_CopyBuffer {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source, size_t count);

// A heap-backed byte buffer: data, owning heap, capacity.
struct Buffer {
    void* data;         // 00
    void* heap;         // 08
    uint32_t capacity;  // 10

    void BGSSaveLoadScrapBuffer_CopyBuffer(const void* source, uint32_t size);
};
// Free a block from a heap.
void ScrapHeap_Deallocate(void* heap, void* block);
// Allocate a block of at least `size` bytes.
void BGSSaveLoadScrapBuffer_AllocateBuffer(Buffer* buffer, uint32_t size);

// Copy `size` bytes from `source` into the buffer, reallocating when it is too small.
void Buffer::BGSSaveLoadScrapBuffer_CopyBuffer(const void* source, uint32_t size)
{
    if (capacity < size)
    {
        if (data != NULL)
        {
            ScrapHeap_Deallocate(heap, data);
            data = NULL;
            heap = NULL;
            capacity = 0;
        }
        BGSSaveLoadScrapBuffer_AllocateBuffer(this, size);
    }
    memcpy_s(data, size, source, size);
}
}   // namespace ns_BGSSaveLoadScrapBuffer_CopyBuffer

// @f4 0x140657ec0
namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_NiTexture_BSTArrayHeapAllocator_DestructItems

// @f4 0x140657f90
namespace ns_BSTScatterTableKernel_GetAt_Sky_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_Sky_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Sky_2

// @f4 0x140657ff0
namespace ns_BSTScatterTableBase_GetAtImpl_BSMultiBoundNode_BSPointerHandle {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSMultiBoundNode_BSPointerHandle(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSMultiBoundNode_BSPointerHandle

// @f4 0x140658130
namespace ns_BGSSaveGameBuffer_GetBuffer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BGSSaveGameBuffer_GetBuffer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BGSSaveGameBuffer_GetBuffer

// @f4 0x140658140
namespace ns_Sky_GetClouds {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* Sky_GetClouds(Obj* self) { return self->m_value; }
}   // namespace ns_Sky_GetClouds

// @f4 0x140658150
namespace ns_Clouds_GetCloudsGeo {
struct Object
{
    void* Clouds_GetCloudsGeo(int32_t index) const;

    uint8_t unk00[0x10];
    void* items[1]; // 0x10
};

// Returns the item at the index.
void* Object::Clouds_GetCloudsGeo(int32_t index) const
{
    return items[index];
}
}   // namespace ns_Clouds_GetCloudsGeo

// @f4 0x140658160
namespace ns_TESWeather_GetColor {
// Reasoned: a table of 32-bit values with 8 columns at 0xac8.
struct TESWeather_GetColor_Object
{
    int32_t TESWeather_GetColor(int32_t row, int32_t column) const;

    uint8_t unk000[0xac8];
    int32_t values[1][8]; // 0xac8
};

int32_t TESWeather_GetColor_Object::TESWeather_GetColor(int32_t row, int32_t column) const
{
    return values[row][column];
}
}   // namespace ns_TESWeather_GetColor

// @f4 0x140658180
namespace ns_Sky_GetCurrentRoomLightingTemplate {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
    char pad030[0x100 - 0x30];
    void* parent;                          // 0x100
};

struct RefGuard
{
    Reference* ptr;
    explicit RefGuard(Reference* p) : ptr(p) {}
    ~RefGuard() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

struct Owner
{
    char pad00[0x30];
    uint32_t handle;                       // 0x30
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, Reference** reference) throw();
void* ExtraDataList_GetRoomLightingTemplate(void* parent) throw();

void* Sky_GetCurrentRoomLightingTemplate(Owner* owner)
{
    Reference* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&owner->handle, &found);
    RefGuard reference(found);
    if (reference.ptr)
        return ExtraDataList_GetRoomLightingTemplate(reference.ptr->parent);
    return 0;
}
}   // namespace ns_Sky_GetCurrentRoomLightingTemplate

// @f4 0x140658210
namespace ns_Sky_GetEndSunsetColors {
struct Object
{
    uint8_t unk00[0x40];
    uint8_t* unk40;
    uint8_t unk48[0x394 - 0x48];
    uint32_t flags;
};

extern float real_3e2aaaab;
extern float Sky_fDaytimeColorExtension_uValue_str;
extern float real_41bfeb85;
extern float Sky_GetSunsetEnd_fcache;
extern float Sky_GetEndSunsetColors_fcache;

float Sky_GetEndSunsetColors(Object* state)
{
    uint32_t flags = state->flags;
    if ((flags & 0x4000) == 0)
        return Sky_GetEndSunsetColors_fcache;

    if ((flags & 0x1000) != 0 && state->unk40 != 0)
    {
        uint8_t value = state->unk40[0x83];
        Sky_GetSunsetEnd_fcache = (float)(int)value * real_3e2aaaab;
        state->flags &= 0xffffefff;
    }

    float total = Sky_fDaytimeColorExtension_uValue_str + Sky_GetSunsetEnd_fcache;
    if (total > real_41bfeb85)
    {
        *(uint32_t*)&Sky_GetEndSunsetColors_fcache = 0x41bfeb85u;
        state->flags &= 0xffffbfff;
        return Sky_GetEndSunsetColors_fcache;
    }

    Sky_GetEndSunsetColors_fcache = total;
    state->flags &= 0xffffbfff;
    return Sky_GetEndSunsetColors_fcache;
}
}   // namespace ns_Sky_GetEndSunsetColors

// @f4 0x1406582b0
namespace ns_TESWeather_GetFogColorScale {
class TESWeather {
public:
    enum ColorType { FogNear = 1, FogFar = 12, FogHighNear = 17, FogHighFar = 18 };
    enum ColorTime : int;
    float GetFogColorScale(ColorType aeColorType, ColorTime aeColorTime);
private:
    enum { FogScaleRowCount = 4 };
    unsigned char precedingWeatherData[0xd28];
    float FogColorScales[FogScaleRowCount][8];
};

// src: PC_PDB_2019 0x1406582b0
float TESWeather::GetFogColorScale(ColorType aeColorType, ColorTime aeColorTime)
{
    unsigned int row = 0;
    switch (aeColorType) {
    case FogNear: break;
    case FogFar: row = 1; break;
    case FogHighNear: row = 2; break;
    case FogHighFar: row = 3; break;
    default: row = FogScaleRowCount; break;
    }

    return row < FogScaleRowCount ? FogColorScales[row][aeColorTime] : 1.0f;
}
}   // namespace ns_TESWeather_GetFogColorScale

// @f4 0x140658300
namespace ns_TESWeather_GetFogData {
// Reasoned: value i of the float array at 0xa80.
struct TESWeather_GetFogData_Object
{
    float TESWeather_GetFogData(int32_t index) const;

    uint8_t unk000[0xa80];
    float   values[1]; // 0xa80
};

float TESWeather_GetFogData_Object::TESWeather_GetFogData(int32_t index) const
{
    return values[index];
}
}   // namespace ns_TESWeather_GetFogData

// @f4 0x140658310
namespace ns_TESWeather_GetGodRays {
struct TargetStruct
{
    uint8_t unk00[0xe38];
    uint64_t data[8];
};

extern "C" uint64_t TESWeather_GetGodRays(TargetStruct* self, uint32_t index)
{
    if (index < 8)
    {
        return self->data[index];
    }

    return 0;
}
}   // namespace ns_TESWeather_GetGodRays

// @f4 0x140658330
namespace ns_Sky_GetHideSky {
// An object with packed flags at +0x394.  src: reasoned name
struct Flags {
    char unknown000[0x394];
    uint32_t bits;

    uint32_t Sky_GetHideSky() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::Sky_GetHideSky() const
{
    return (bits >> 7) & 1;
}
}   // namespace ns_Sky_GetHideSky

// @f4 0x140658340
namespace ns_TESWeather_GetImageSpace {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESImageSpace_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESWeather_GetImageSpace(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8) + 0xdf8);
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = TESForm_GetFormByNumericID(0x167);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESImageSpace_RTTI_Type_Descriptor), 0);
    return callResult2;
}
}   // namespace ns_TESWeather_GetImageSpace

// @f4 0x140658540
namespace ns_TempLoadGameBuffer_GetVersion {
unsigned char TempLoadGameBuffer_GetVersion(void* self)
{
    return 0xFF;
}
}   // namespace ns_TempLoadGameBuffer_GetVersion

// @f4 0x140658550
namespace ns_TESClimate_GetVolatilityIndex {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x84.
uint8_t TESClimate_GetVolatilityIndex(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x84);
}
}   // namespace ns_TESClimate_GetVolatilityIndex

// @f4 0x140658560
namespace ns_TESClimate_GetWeatherOfType {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void TESWeatherList_GetWeatherOfType(void*);

void TESClimate_GetWeatherOfType(Object* apArg1)
{
    TESWeatherList_GetWeatherOfType(&apArg1->m50);
}
}   // namespace ns_TESClimate_GetWeatherOfType

// @f4 0x140658570
namespace ns_BSTScatterTableKernel_HashToEntry_BSMultiBoundNode {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSMultiBoundNode(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSMultiBoundNode

// @f4 0x140658590
namespace ns_SkySound_IsFlaggedToBeKilled {
// Reasoned: the top bit of the word at 0x1c.
struct SkySound_IsFlaggedToBeKilled_Object
{
    bool SkySound_IsFlaggedToBeKilled() const;

    uint8_t  unk00[0x1c];
    uint32_t flags; // 0x1c
};

bool SkySound_IsFlaggedToBeKilled_Object::SkySound_IsFlaggedToBeKilled() const
{
    return (flags & 0x80000000) > 0;
}
}   // namespace ns_SkySound_IsFlaggedToBeKilled

// @f4 0x1406585a0
namespace ns_Sky_SkyStaticRefData_IsValidForCurrentWeather {
struct Object
{
    bool Sky_SkyStaticRefData_IsValidForCurrentWeather() const;

    uint8_t unk00[0x4];
    uint8_t flags; // 0x04
};

// Whether flag bit 0 is set.
bool Object::Sky_SkyStaticRefData_IsValidForCurrentWeather() const
{
    return (flags & 1) != 0;
}
}   // namespace ns_Sky_SkyStaticRefData_IsValidForCurrentWeather

// @f4 0x1406585b0
namespace ns_Sky_SkyStaticRefData_IsValidForLastWeather {
struct Object
{
    uint32_t Sky_SkyStaticRefData_IsValidForLastWeather() const;

    uint8_t unk00[0x4];
    uint8_t unkBits : 1; // 0x04
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object::Sky_SkyStaticRefData_IsValidForLastWeather() const
{
    return flag;
}
}   // namespace ns_Sky_SkyStaticRefData_IsValidForLastWeather

// @f4 0x1406585c0
namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_MoveItems {
struct Sky_SkyStaticRefData;  // Sky::SkyStaticRefData

// BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator>
struct Sky_SkyStaticRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Sky_SkyStaticRefDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(Sky::SkyStaticRefData) */);
}
}   // namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140658600
namespace ns_TESWeather_QAurora {
extern "C" {
    int32_t BSFixedString_QLength(void* param_rcx);
}

extern "C" bool TESWeather_QAurora(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0xF80);
    int32_t result = BSFixedString_QLength(target);

    return (result != 0);
}
}   // namespace ns_TESWeather_QAurora

// @f4 0x140658790
namespace ns_BSSimpleList_ReferenceEffect_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_ReferenceEffect_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_ReferenceEffect_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_ReferenceEffect_RemoveAll

// @f4 0x140658860
namespace ns_BSSimpleList_SkySound_RemoveAll {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_SkySound_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_SkySound_RemoveAll(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            BSSimpleList_SkySound_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_SkySound_RemoveAll

// @f4 0x1406588f0
namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_Sky_SkyStaticRefData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140658980
namespace ns_BGSSaveLoadScrapBuffer_SetBufferSize {
extern "C" void ScrapHeap_Deallocate(void* allocator, void* data);
extern "C" void BGSSaveLoadScrapBuffer_AllocateBuffer(void* self, uint32_t count);

struct Container {
    void* data;
    void* allocator;
    uint32_t capacity;
};

extern "C" void BGSSaveLoadScrapBuffer_SetBufferSize(Container* self, uint32_t count)
{
    if (self->capacity < count) {
        void* data = self->data;
        if (data != nullptr) {
            ScrapHeap_Deallocate(self->allocator, data);
            self->data = nullptr;
            self->allocator = nullptr;
            self->capacity = 0;
        }
        BGSSaveLoadScrapBuffer_AllocateBuffer(self, count);
    }
}
}   // namespace ns_BGSSaveLoadScrapBuffer_SetBufferSize

// @f4 0x1429da570
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky

// @f4 0x1429da5a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Sky {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Sky(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Sky

// @f4 0x1429da5b0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Sky {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Sky

// @f4 0x1429da600
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky

// @f4 0x1429da610
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky

// @f4 0x1429da620
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky

// @f4 0x1429da630
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky

// @f4 0x1429da640
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky

// @f4 0x1429da650
namespace ns_init_Sky_fDaytimeColorExtension {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting Sky_fDaytimeColorExtension;
void SettingDestructor_fDaytimeColorExtension();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDaytimeColorExtension"
void InitGameSetting_fDaytimeColorExtension()
{
    GameSettingCollection::Register(&Sky_fDaytimeColorExtension, 0.5f);
    atexit_atonexit(SettingDestructor_fDaytimeColorExtension);
}
}   // namespace ns_init_Sky_fDaytimeColorExtension

// @f4 0x1429da6c0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Sky {
extern uint8_t atexit_BSAttachTechniques_AttachTechniqueM_Sky;
void* atexit_atonexit(void*);

void* init_BSAttachTechniques_AttachTechniqueM_Sky(void) {
    return atexit_atonexit(&atexit_BSAttachTechniques_AttachTechniqueM_Sky);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Sky

// @f4 0x1429da6d0
namespace ns_init_DEG_15_Sky {
extern float DEG_1_Sky;
extern float real_41700000;
extern float DEG_15_Sky;

void init_DEG_15_Sky()
{
	DEG_15_Sky = real_41700000 * DEG_1_Sky;
}
}   // namespace ns_init_DEG_15_Sky

// @f4 0x1429da6f0
namespace ns_init_DEG_1_Sky {
extern float DEG_TO_RAD_Sky;
extern float DEG_1_Sky;

void init_DEG_1_Sky()
{
    DEG_1_Sky = DEG_TO_RAD_Sky;
}
}   // namespace ns_init_DEG_1_Sky

// @f4 0x1429da710
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Sky {
extern unsigned char EmptyIdentifierSC_Sky[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Sky()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Sky, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Sky

// @f4 0x1429da720
namespace ns_init_VertibirdWeather_DO {
extern unsigned char VertibirdWeather_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VertibirdWeather_DO();

void init_VertibirdWeather_DO()
{
    BGSDefaultObject_ctor(VertibirdWeather_DO, "VertibirdWeather_DO", 0x39, "Weather override for when the player is riding a Vertibird.");
    atexit_atonexit(atexit_VertibirdWeather_DO);
}
}   // namespace ns_init_VertibirdWeather_DO

// @f4 0x1429da820
namespace ns_init_bPrecipitationOcclusion {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bPrecipitationOcclusion;   // INIPrefSetting "bPrecipitationOcclusion:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_bPrecipitationOcclusion();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bPrecipitationOcclusion:Display": registers it with the INIPrefSettingCollection.
// src: STRING "bPrecipitationOcclusion:Display" (the key of the setting at bPrecipitationOcclusion)
void InitINIPrefSetting_bPrecipitationOcclusion_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&bPrecipitationOcclusion);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bPrecipitationOcclusion);
}
}   // namespace ns_init_bPrecipitationOcclusion

// @f4 0x1429daa40
namespace ns_init_bhkConvert_fBS2HkScaleSC_Sky {
extern float fHk2BSScaleSC_Sky;
extern float fBS2HkScaleSC_Sky;

float init_bhkConvert_fBS2HkScaleSC_Sky()
{
    fBS2HkScaleSC_Sky = 1.0f / fHk2BSScaleSC_Sky;
    return 1.0f / fHk2BSScaleSC_Sky;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Sky

// @f4 0x1429daa60
namespace ns_init_fFullDepthReciprocal {
extern float fUnderwaterFullDepth_uValue_str;
extern float fFullDepthReciprocal;

float init_fFullDepthReciprocal()
{
    fFullDepthReciprocal = 1.0f / fUnderwaterFullDepth_uValue_str;
    return 1.0f / fUnderwaterFullDepth_uValue_str;
}
}   // namespace ns_init_fFullDepthReciprocal

// @f4 0x1429dad20
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Sky {
extern float DEG_15_Sky;
extern float fMaxAngleToConsiderForwardC_Sky;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Sky()
{
    fMaxAngleToConsiderForwardC_Sky = DEG_15_Sky;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Sky

// @f4 0x1429daf70
namespace ns_init_fSecundaZOffset {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fSecundaZOffset;
void SettingDestructor_fSecundaZOffset();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSecundaZOffset"
void InitGameSetting_fSecundaZOffset()
{
    GameSettingCollection::Register(&fSecundaZOffset, 50.0f);
    atexit_atonexit(SettingDestructor_fSecundaZOffset);
}
}   // namespace ns_init_fSecundaZOffset

// @f4 0x1429db050
namespace ns_init_fSkyStaticFadeStart {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fSkyStaticFadeStart;
void DestroyINISetting_fSkyStaticFadeStart_Weather();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSkyStaticFadeStart:Weather"
void InitINISetting_fSkyStaticFadeStart_Weather()
{
    INISettingCollection::Register(&fSkyStaticFadeStart, 20000.0f);
    atexit_atonexit(DestroyINISetting_fSkyStaticFadeStart_Weather);
}
}   // namespace ns_init_fSkyStaticFadeStart

// @f4 0x1429db0c0
namespace ns_init_Movement_Constants_fSmallAngleS_Sky {
extern float DEG_1_Sky;
extern float fSmallAngleS_Sky;

void init_Movement_Constants_fSmallAngleS_Sky()
{
    fSmallAngleS_Sky = DEG_1_Sky;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Sky

// @f4 0x1429db0e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Sky {
extern float DEG_1_Sky;
extern float fSmallAngleSpeedS_Sky;

void init_Movement_Constants_fSmallAngleSpeedS_Sky()
{
    fSmallAngleSpeedS_Sky = DEG_1_Sky;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Sky

// @f4 0x1429db850
namespace ns_init_bhkConvert_vBS2HkScaleSC_Sky {
extern float fBS2HkScaleSC_Sky;
extern float vBS2HkScaleSC_Sky;
extern float vBS2HkScaleSC_m128_f32_1_Sky;
extern float vBS2HkScaleSC_m128_f32_2_Sky;

void init_bhkConvert_vBS2HkScaleSC_Sky()
{
	vBS2HkScaleSC_Sky = fBS2HkScaleSC_Sky;
	vBS2HkScaleSC_m128_f32_1_Sky = fBS2HkScaleSC_Sky;
	vBS2HkScaleSC_m128_f32_2_Sky = fBS2HkScaleSC_Sky;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Sky

// @f4 0x1429db880
namespace ns_init_bhkConvert_vHk2BSScaleSC_Sky {
extern float fHk2BSScaleSC_Sky;
extern float vHk2BSScaleSC_Sky;
extern float vHk2BSScaleSC_m128_f32_1_Sky;
extern float vHk2BSScaleSC_m128_f32_2_Sky;

// Copies the default value into the three components.  src: reasoned name
void Globals_InitDefaultVector()
{
    float value = fHk2BSScaleSC_Sky;
    vHk2BSScaleSC_Sky = value;
    vHk2BSScaleSC_m128_f32_1_Sky = value;
    vHk2BSScaleSC_m128_f32_2_Sky = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Sky

// @f4 0x142b70ac0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Sky

// @f4 0x142b70b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Sky

// @f4 0x142b70b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Sky

// @f4 0x142b70b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Sky

// @f4 0x142b70b50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Sky

// @f4 0x142b70b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Sky

// @f4 0x142b70b70
namespace ns_atexit_Sky_fDaytimeColorExtension {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fDaytimeColorExtension" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Sky_fDaytimeColorExtension;

void SettingDestructor_fDaytimeColorExtension()
{
    Sky_fDaytimeColorExtension = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Sky_fDaytimeColorExtension);

    Setting_dtor(&Sky_fDaytimeColorExtension);
}
}   // namespace ns_atexit_Sky_fDaytimeColorExtension

// @f4 0x142b70bb0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Sky {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Sky;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Sky() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_Sky); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Sky

// @f4 0x142b70bc0
namespace ns_atexit_VertibirdWeather_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VertibirdWeather_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_VertibirdWeather_DO() { BGSDefaultObject_dtor(&VertibirdWeather_DO); }
}   // namespace ns_atexit_VertibirdWeather_DO

// @f4 0x142b70c50
namespace ns_atexit_bPrecipitationOcclusion {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "bPrecipitationOcclusion:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bPrecipitationOcclusion;

void SettingDestructor_bPrecipitationOcclusion_Display()
{
    bPrecipitationOcclusion = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&bPrecipitationOcclusion);

    Setting_dtor(&bPrecipitationOcclusion);
}
}   // namespace ns_atexit_bPrecipitationOcclusion

// @f4 0x142b71050
namespace ns_atexit_fSecundaZOffset {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fSecundaZOffset" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fSecundaZOffset;

void SettingDestructor_fSecundaZOffset()
{
    fSecundaZOffset = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fSecundaZOffset);

    Setting_dtor(&fSecundaZOffset);
}
}   // namespace ns_atexit_fSecundaZOffset

// @f4 0x142b710d0
namespace ns_atexit_fSkyStaticFadeStart {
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

// The INI setting "fSkyStaticFadeStart:Weather".
extern SettingT<INISettingCollection> fSkyStaticFadeStart;

// Exit-time destructor of the INI setting "fSkyStaticFadeStart:Weather".  src: STRING "fSkyStaticFadeStart:Weather" (the setting's key)
void DestroyINISetting_fSkyStaticFadeStart_Weather()
{
    fSkyStaticFadeStart.~SettingT();
}
}   // namespace ns_atexit_fSkyStaticFadeStart
