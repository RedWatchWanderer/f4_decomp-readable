// Functions of shared/tesforms/world/TESWaterForm in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "Setting.h"
#include <math.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <stdlib.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BaseFormComponent.h"
#include "shared/BGSLocalizedString.h"
#include "shared/NiColorA.h"
#include "shared/RefCounted.h"
#include "types/BGSMaterialType.h"
#include "types/TESFullName.h"
#include "types/TESImageSpace.h"
#include "types/TESTexture.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "BSFixedString.h"

// @f4 0x1404883f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESWaterForm_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140488410  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESWaterForm_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESWaterForm_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140488450  shared/tesforms/world/TESWaterForm.cpp:108
namespace ns_WaterShaderData_ctor {
struct WaterShaderData;
void WaterShaderData_Initialize(void* apThis);

void* WaterShaderData_ctor(WaterShaderData* apThis)
{
	WaterShaderData_Initialize(apThis);
	return apThis;
}
}   // namespace ns_WaterShaderData_ctor

// @f4 0x140488470  shared/tesforms/world/TESWaterForm.cpp:113
namespace ns_WaterShaderData_Initialize {
// src: PC_PDB_2019 0x140488470

class WaterShaderData
{
public:
    void Initialize();

    float         MaxDepth;                  // 0x00
    unsigned int  ShallowWaterColor;         // 0x04
    unsigned int  DeepWaterColor;            // 0x08
    float         ShallowFogColorRange;      // 0x0c
    float         DeepFogColorRange;         // 0x10
    float         ShallowAlpha;              // 0x14
    float         DeepAlpha;                 // 0x18
    float         ShallowFogAlphaRange;      // 0x1c
    float         DeepFogAlphaRange;         // 0x20
    unsigned int  UnderwaterFogColor;        // 0x24
    float         UnderwaterFogAmount;       // 0x28
    float         UnderwaterFogDistNear;     // 0x2c
    float         UnderwaterFogDistFar;      // 0x30
    float         NormalMagnitude;           // 0x34
    float         NormalFalloffShallow;      // 0x38
    float         NormalFalloffDeep;         // 0x3c
    float         ReflectionAmount;          // 0x40
    float         FresnelAmount;             // 0x44
    float         SurfaceEffectFalloff;      // 0x48
    float         DisplacementForce;         // 0x4c
    float         DisplacementVelocity;      // 0x50
    float         DisplacementFalloff;       // 0x54
    float         DisplacementDampener;      // 0x58
    float         DisplacementSize;          // 0x5c
    unsigned int  ReflectionWaterColor;      // 0x60
    float         SunSpecularPower;          // 0x64
    float         SunSpecularMagnitude;      // 0x68
    float         SunSparklePower;           // 0x6c
    float         SunSparkleMagnitude;       // 0x70
    float         LightRadius;               // 0x74
    float         LightBrightness;           // 0x78
    float         Shininess;                 // 0x7c
    float         NoiseWindDirectionA[3];    // 0x80
    float         NoiseWindSpeedA[3];        // 0x8c
    float         AmplitudeA[3];             // 0x98
    float         UVScaleA[3];               // 0xa4
    float         NoiseFalloff[3];           // 0xb0
    float         SiltAmount;                // 0xbc
    unsigned int  LightSiltColor;            // 0xc0
    unsigned int  DarkSiltColor;             // 0xc4
    bool          SsrEnabled;                // 0xc8
};

void WaterShaderData::Initialize()
{
    UnderwaterFogDistNear = 0.0f;
    MaxDepth = 8192.0f;
    ShallowWaterColor = 0x00808000;
    DeepWaterColor = 0x00190000;
    ShallowFogColorRange = 0.6f;
    DeepFogColorRange = 0.3f;
    ShallowAlpha = 0.0f;
    DeepAlpha = 1.0f;
    ShallowFogAlphaRange = 1.0f;
    DeepFogAlphaRange = 0.5f;
    UnderwaterFogColor = 0x00808000;
    UnderwaterFogDistFar = 1000.0f;
    UnderwaterFogAmount = 1.0f;
    NormalMagnitude = 0.5f;
    NormalFalloffShallow = 1.0f;
    NormalFalloffDeep = 0.75f;
    ReflectionAmount = 0.5f;
    FresnelAmount = 0.025f;
    SurfaceEffectFalloff = 0.9f;
    DisplacementForce = 0.4f;
    DisplacementVelocity = 0.6f;
    DisplacementFalloff = 0.985f;
    DisplacementDampener = 10.0f;
    DisplacementSize = 0.05f;
    ReflectionWaterColor = 0x00ffffff;
    SunSpecularPower = 50.0f;
    SunSpecularMagnitude = 1.0f;
    SunSparklePower = 1.0f;
    SunSparkleMagnitude = 1.0f;
    LightRadius = 100000.0f;
    LightBrightness = 1.0f;
    Shininess = 100.0f;
    NoiseWindDirectionA[1] = 0.0f;
    NoiseWindDirectionA[2] = 0.0f;
    NoiseWindDirectionA[0] = 0.0f;
    NoiseWindSpeedA[1] = 0.0f;
    NoiseWindSpeedA[2] = 0.0f;
    NoiseWindSpeedA[0] = 0.0f;
    AmplitudeA[1] = 0.0f;
    AmplitudeA[2] = 0.0f;
    AmplitudeA[0] = 0.0f;
    UVScaleA[2] = 100.0f;
    UVScaleA[1] = 100.0f;
    UVScaleA[0] = 100.0f;
    NoiseFalloff[2] = 300.0f;
    NoiseFalloff[1] = 300.0f;
    NoiseFalloff[0] = 300.0f;
    SiltAmount = 0.0f;
    LightSiltColor = 0xffffffff;
    DarkSiltColor = 0;
    SsrEnabled = true;
}
}   // namespace ns_WaterShaderData_Initialize

// @f4 0x1404885d0  shared/tesforms/world/TESWaterForm.cpp:726
struct WaterShaderData {
    float MaxDepth;
    uint32_t ShallowWaterColor;
    uint32_t DeepWaterColor;
    float ShallowFogColorRange;
    float DeepFogColorRange;
    float ShallowAlpha;
    float DeepAlpha;
    float ShallowFogAlphaRange;
    float DeepFogAlphaRange;
    uint32_t UnderwaterFogColor;
    float UnderwaterFogAmount;
    float UnderwaterFogDistNear;
    float UnderwaterFogDistFar;
    float NormalMagnitude;
    float NormalFalloffShallow;
    float NormalFalloffDeep;
    float ReflectionAmount;
    float FresnelAmount;
    float SurfaceEffectFalloff;
    float DisplacementForce;
    float DisplacementVelocity;
    float DisplacementFalloff;
    float DisplacementDampener;
    float DisplacementSize;
    uint32_t ReflectionWaterColor;
    float SunSpecularPower;
    float SunSpecularMagnitude;
    float SunSparklePower;
    float SunSparkleMagnitude;
    float LightRadius;
    float LightBrightness;
    float Shininess;
    float layer1WindDirection;
    float layer2WindDirection;
    float layer3WindDirection;
    float layer1WindSpeed;
    float layer2WindSpeed;
    float layer3WindSpeed;
    float layer1Amplitude;
    float layer2Amplitude;
    float layer3Amplitude;
    float layer1UvScale;
    float layer2UvScale;
    float layer3UvScale;
    float layer1NoiseFalloff;
    float layer2NoiseFalloff;
    float layer3NoiseFalloff;
    float SiltAmount;
    uint32_t LightSiltColor;
    uint32_t DarkSiltColor;
    uint8_t SsrEnabled;
};

namespace BSStreamer {
struct ScrapStreamer {
    const uint8_t* BufferA;
    uint32_t uiSize;
    const uint8_t* pLoc;
    uint16_t usVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *pLoc;
            ++pLoc;
        }
    }

    void Skip(size_t count)
    {
        pLoc += count;
    }

    bool HasData() const
    {
        return static_cast<uint32_t>(pLoc - BufferA) < uiSize;
    }
};
}

void WaterShaderData_LoadFrom(WaterShaderData* water, BSStreamer::ScrapStreamer& reader)
{
    if (reader.usVersion < 120) {
        reader.Skip(16);
        reader.Read(water->SunSpecularPower);
        reader.Read(water->ReflectionAmount);
        reader.Read(water->FresnelAmount);
        reader.Skip(12);
        reader.Read(water->ShallowWaterColor);
        reader.Read(water->DeepWaterColor);
        reader.Read(water->ReflectionWaterColor);
        // Skip the two-byte legacy header and its 22-byte payload.
        const uint8_t* legacyCursor = reader.pLoc;
        for (size_t byte = 0; byte < sizeof(uint16_t); ++byte) {
            reader.pLoc = ++legacyCursor;
        }
        reader.pLoc = legacyCursor + 22;
        reader.Read(water->DisplacementForce);
        reader.Read(water->DisplacementVelocity);
        reader.Read(water->DisplacementFalloff);
        reader.Read(water->DisplacementDampener);
        reader.Read(water->DisplacementSize);
        reader.Read(water->layer1NoiseFalloff);
        reader.Read(water->layer1WindDirection);
        reader.Read(water->layer2WindDirection);
        reader.Read(water->layer3WindDirection);
        reader.Read(water->layer1WindSpeed);
        reader.Read(water->layer2WindSpeed);
        reader.Read(water->layer3WindSpeed);
        reader.Read(water->layer2NoiseFalloff);
        reader.Read(water->layer3NoiseFalloff);
        reader.Skip(8);
        reader.Read(water->UnderwaterFogAmount);
        reader.Read(water->UnderwaterFogDistNear);
        reader.Read(water->UnderwaterFogDistFar);
        reader.Skip(4);
        reader.Read(water->Shininess);
        reader.Skip(4);
        reader.Read(water->LightRadius);
        reader.Read(water->LightBrightness);
        reader.Read(water->layer1UvScale);
        reader.Read(water->layer2UvScale);
        reader.Read(water->layer3UvScale);
        reader.Read(water->layer1Amplitude);
        reader.Read(water->layer2Amplitude);
        reader.Read(water->layer3Amplitude);
        reader.Skip(4);
        reader.Read(water->SunSparkleMagnitude);
        reader.Read(water->SunSpecularMagnitude);
        reader.Skip(16);
        reader.Read(water->SunSparklePower);
        return;
    }

    reader.Read(water->MaxDepth);
    reader.Read(water->ShallowWaterColor);
    reader.Read(water->DeepWaterColor);
    reader.Read(water->ShallowFogColorRange);
    reader.Read(water->DeepFogColorRange);
    reader.Read(water->ShallowAlpha);
    reader.Read(water->DeepAlpha);
    reader.Read(water->ShallowFogAlphaRange);
    reader.Read(water->DeepFogAlphaRange);
    reader.Read(water->UnderwaterFogColor);
    reader.Read(water->UnderwaterFogAmount);
    reader.Read(water->UnderwaterFogDistNear);
    reader.Read(water->UnderwaterFogDistFar);
    reader.Read(water->NormalMagnitude);
    reader.Read(water->NormalFalloffShallow);
    reader.Read(water->NormalFalloffDeep);
    reader.Read(water->ReflectionAmount);
    reader.Read(water->FresnelAmount);
    reader.Read(water->SurfaceEffectFalloff);
    reader.Read(water->DisplacementForce);
    reader.Read(water->DisplacementVelocity);
    reader.Read(water->DisplacementFalloff);
    reader.Read(water->DisplacementDampener);
    reader.Read(water->DisplacementSize);
    reader.Read(water->ReflectionWaterColor);
    reader.Read(water->SunSpecularPower);
    reader.Read(water->SunSpecularMagnitude);
    reader.Read(water->SunSparklePower);
    reader.Read(water->SunSparkleMagnitude);
    reader.Read(water->LightRadius);
    reader.Read(water->LightBrightness);
    reader.Read(water->Shininess);
    reader.Read(water->layer1WindDirection);
    reader.Read(water->layer2WindDirection);
    reader.Read(water->layer3WindDirection);
    reader.Read(water->layer1WindSpeed);
    reader.Read(water->layer2WindSpeed);
    reader.Read(water->layer3WindSpeed);
    reader.Read(water->layer1Amplitude);
    reader.Read(water->layer2Amplitude);
    reader.Read(water->layer3Amplitude);
    reader.Read(water->layer1UvScale);
    reader.Read(water->layer2UvScale);
    reader.Read(water->layer3UvScale);
    reader.Read(water->layer1NoiseFalloff);
    reader.Read(water->layer2NoiseFalloff);
    reader.Read(water->layer3NoiseFalloff);

    if (reader.HasData()) {
        reader.Read(water->SiltAmount);
        reader.Read(water->LightSiltColor);
        reader.Read(water->DarkSiltColor);
        if (reader.HasData())
            reader.Read(water->SsrEnabled);
    }
}

// @f4 0x140489cd0  shared/tesforms/world/TESWaterForm.cpp:205
namespace ns_TESWaterForm_dtor {
struct TESWaterForm;
struct NiTexture;
struct NiRefObject;
struct Object4;
struct TESObjectACTI;
struct Object6;

struct TESWaterForm
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x3f];
    unsigned char m68; // +0x68
    uint8_t pad69[0xf];
    unsigned char m78; // +0x78
    uint8_t pad79[0xf];
    unsigned char m88; // +0x88
    uint8_t pad89[0x147];
    NiTexture* spNoiseTexture0_m_pObject; // +0x1d0
    NiRefObject* spNoiseTexture1_m_pObject; // +0x1d8
    Object4* spNoiseTexture2_m_pObject; // +0x1e0
    TESObjectACTI* pPlaceableAutoWater; // +0x1e8
    Object6* pPlaceableLODWater; // +0x1f0
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct TESObjectACTI
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual ~Object6();
};


extern unsigned char BaseFormComponent_vftable[];
extern unsigned char TESWaterForm_vftable_TESForm[];
extern unsigned char TESWaterForm_vftable_TESFullName[];
void TESForm_dtor(void*);
void* TESTexture_dtor(void*);
void* BSFixedStringCS_dtor(void*);

void TESWaterForm_dtor(TESWaterForm* apThis)
{
    apThis->m0 = TESWaterForm_vftable_TESForm;
    apThis->m20 = TESWaterForm_vftable_TESFullName;
    if (apThis->spNoiseTexture0_m_pObject != 0)
    {
        NiTexture* value = apThis->spNoiseTexture0_m_pObject;
        apThis->spNoiseTexture0_m_pObject = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apThis->spNoiseTexture1_m_pObject != 0)
    {
        NiRefObject* value3 = apThis->spNoiseTexture1_m_pObject;
        apThis->spNoiseTexture1_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apThis->spNoiseTexture2_m_pObject != 0)
    {
        Object4* value5 = apThis->spNoiseTexture2_m_pObject;
        apThis->spNoiseTexture2_m_pObject = 0;
        if (_InterlockedDecrement((long*)&value5->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    if (apThis->pPlaceableAutoWater != 0)
    {
        apThis->pPlaceableAutoWater->vf0(1);
    }
    Object6* pPlaceableLODWater2 = apThis->pPlaceableLODWater;
    apThis->pPlaceableAutoWater = 0;
    if (pPlaceableLODWater2 != 0)
    {
        delete pPlaceableLODWater2;
    }
    Object4* value10 = apThis->spNoiseTexture2_m_pObject;
    apThis->pPlaceableLODWater = 0;
    if (value10 != 0)
    {
        if (_InterlockedDecrement((long*)&value10->m_uiRefCount) == 0)
        {
            value10->DeleteThis();
        }
    }
    if (apThis->spNoiseTexture1_m_pObject != 0)
    {
        NiRefObject* value12 = apThis->spNoiseTexture1_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spNoiseTexture1_m_pObject->m_uiRefCount) == 0)
        {
            value12->DeleteThis();
        }
    }
    if (apThis->spNoiseTexture0_m_pObject != 0)
    {
        NiTexture* value14 = apThis->spNoiseTexture0_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spNoiseTexture0_m_pObject->m_uiRefCount) == 0)
        {
            value14->DeleteThis();
        }
    }
    TESTexture_dtor(&apThis->m88);
    TESTexture_dtor(&apThis->m78);
    TESTexture_dtor(&apThis->m68);
    BSFixedStringCS_dtor(&apThis->m28);
    apThis->m20 = BaseFormComponent_vftable;
    TESForm_dtor(apThis);
}
}   // namespace ns_TESWaterForm_dtor

// @f4 0x140489e30  shared/tesforms/world/TESWaterForm.cpp:225
namespace ns_TESWaterForm_InitializeData {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Sub;

void WaterShaderData_Initialize(Sub* sub);

struct Sub
{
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
    uint64_t pConsumeSpell;
    uint64_t pContactSpell;
    uint64_t spNoiseTexture0;
    uint64_t spNoiseTexture1;
    uint64_t spNoiseTexture2;
    uint64_t pPlaceableAutoWater;
    uint64_t pPlaceableLODWater;
    uint64_t pWaterShaderMaterial;
    uint64_t unk150;
    uint64_t pImageSpace;
    uint32_t rawX;
    uint32_t kLinearVelocity_y;
    uint32_t kLinearVelocity_z;
    float kAngularVelocity_x;
    float kAngularVelocity_y;
    float kAngularVelocity_z;
};

struct TESWaterForm
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t NoiseTexture0_TextureName;
    uint64_t unk78;
    uint64_t NoiseTexture1_TextureName;
    uint64_t unk88;
    uint64_t NoiseTexture2_TextureName;
    uint8_t cAlpha;
    uint8_t cFlags;
    uint16_t unk9a;
    uint32_t unk9c;
    uint64_t pMaterialType;
    uint64_t pWaterSound;
    Sub Data;
};

void TESWaterForm_InitializeData(TESWaterForm* object)
{
    object->cAlpha = 0x4b; object->cFlags = 0x0;
    object->pWaterSound = 0;
    object->pMaterialType = 0;
    object->Data.pImageSpace = 0;
    object->Data.kAngularVelocity_x = NiPoint3_ZERO;
    object->Data.kAngularVelocity_y = NiPoint3_ZERO_y;
    object->Data.kAngularVelocity_z = NiPoint3_ZERO_z;
    (&object->Data.rawX)[0] = *(uint32_t*)&object->Data.kAngularVelocity_x;
    object->Data.kLinearVelocity_y = *(uint32_t*)&object->Data.kAngularVelocity_y;
    object->Data.kLinearVelocity_z = *(uint32_t*)&object->Data.kAngularVelocity_z;
    WaterShaderData_Initialize(&object->Data);
    object->Data.unkd0 = 0;
    object->Data.unkd8 = 0;
    object->Data.unke0 = 0;
}
}   // namespace ns_TESWaterForm_InitializeData

// @f4 0x140489ef0  shared/tesforms/world/TESWaterForm.cpp:245
namespace ns_TESWaterForm_Load {
class BSFile;
class TESObjectCELL;
class TESFile
{
public:
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    unsigned char ThreadSafeFileMap[0x30];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    uint32_t m_currentform_form;
    uint32_t m_currentform_length;
    uint32_t m_currentform_flags;
    uint32_t m_currentform_iFormID;
    uint32_t m_currentform_iVersionControl;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

struct MemoryManager_AutoScrapBuffer
{
    void* pPtr;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct TESTexture
{
    void* textureClass;
    const char* TextureName;
};

struct WaterShaderData
{
    float MaxDepth;
    uint32_t ShallowWaterColor;
    uint32_t DeepWaterColor;
    float colorRanges[2];
    float depthAlphas[2];
    float alphaRanges[2];
    uint32_t UnderwaterFogColor;
    float underwaterFog[3];
    float normalMagnitudes[3];
    float ReflectionAmount;
    float FresnelAmount;
    float SurfaceEffectFalloff;
    float displacement[5];
    uint32_t ReflectionWaterColor;
    float sunSpecular[2];
    float sunSparkle[2];
    float interiorSpecular[3];
    float NoiseWindDirectionA[3];
    float NoiseWindSpeedA[3];
    float AmplitudeA[3];
    float UVScaleA[3];
    float NoiseFalloff[3];
    float SiltAmount;
    uint32_t LightSiltColor;
    uint32_t DarkSiltColor;
};

struct FullName
{
    void** dispatch;
    const char* name;
};

struct NiPoint3
{
    float x, y, z;
};

struct TESWaterForm : ObjectForm, FullName
{
    bool TESWaterForm_Load(TESFile* file);
    uint64_t waterState30;
    uint64_t waterState38;
    uint64_t waterState40;
    uint64_t waterState48;
    uint64_t waterState50;
    uint64_t waterState58;
    uint64_t waterState60;
    TESTexture noiseTextures[3];
    unsigned char cAlpha, cFlags;

    uint64_t pMaterialType;
    uint64_t pWaterSound;
    WaterShaderData Data;
    uint64_t waterState178;
    uint64_t pWaterWeatherControl[3];
    uint64_t waterState198;
    uint64_t waterState1A0;
    uint64_t waterState1A8;
    uint64_t waterState1B0;
    uint64_t waterState1B8;
    uint64_t pConsumeSpell;
    uint64_t pContactSpell;
    uint64_t spNoiseTexture0;
    uint64_t spNoiseTexture1;
    uint64_t spNoiseTexture2;
    uint64_t pPlaceableAutoWater;
    uint64_t pPlaceableLODWater;
    uint64_t pWaterShaderMaterial;
    uint64_t waterState200;
    uint64_t pImageSpace;
    NiPoint3 kLinearVelocity, kAngularVelocity;
};

extern __declspec(thread) int32_t etMemContextS;
void TESForm_LoadForm(TESWaterForm*, TESFile*);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData_uint(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(TESWaterForm*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(MemoryManager_AutoScrapBuffer*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(MemoryManager_AutoScrapBuffer*);
void BGSMod_Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(TESWaterForm*, TESFile*);

unsigned char TESFile_GetTESForm(TESFile*);
void TESForm_SetInitialized(TESWaterForm*, bool);
void TESFullName_LoadFullNameChunk(FullName*, TESFile*);
void TESTexture_LoadTextureChunk(TESTexture*, TESFile*);
bool TESFile_GetChunkDataStructStream_WaterShaderData(TESFile*, WaterShaderData*);
enum SubrecordType
{
    kVMAD = 0x44414d56,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kDNAM = 0x4d414e44,
    kFULL = 0x4c4c5546,
    kNAM0 = 0x304d414e,
    kNAM1 = 0x314d414e,
    kNAM2 = 0x324d414e,
    kNAM3 = 0x334d414e,
    kNAM4 = 0x344d414e,
    kANAM = 0x4d414e41,
    kFNAM = 0x4d414e46,
    kGNAM = 0x4d414e47,
    kINAM = 0x4d414e49,
    kNNAM = 0x4d414e4e,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kXNAM = 0x4d414e58,
    kYNAM = 0x4d414e59
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool TESWaterForm::TESWaterForm_Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != WATR_ID)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    int32_t chunkid = TESFile_GetTESChunk(apFile);
    typedef void (*ReadComponent)(TESWaterForm*, TESFile*);
    typedef void (*SetEditorID)(TESWaterForm*, const char*);
    typedef void* (*GetObjectTemplate)(TESWaterForm*);
    while (chunkid) {
        switch (chunkid) {
        case kVMAD:
            TESForm_LoadVMData(this, apFile);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, apFile);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            MemoryManager_AutoScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
            char* name = static_cast<char*>(buffer.pPtr);
            TESFile_GetChunkData_uint(apFile, name, apFile->m_actualChunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* ptemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (ptemplate)
                BGSMod_Template_Items_Load(ptemplate, apFile);
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, apFile);
            break;

        case kFULL:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case kDATA:
        case kDNAM:
            if (apFile->m_actualChunkSize > 2)
                TESFile_GetChunkDataStructStream_WaterShaderData(apFile, &Data);
            break;
        case kNNAM:
            TESTexture_LoadTextureChunk(&noiseTextures[0], apFile);
            TESTexture_LoadTextureChunk(&noiseTextures[1], apFile);
            TESTexture_LoadTextureChunk(&noiseTextures[2], apFile);
            break;
        case kNAM2:
            TESTexture_LoadTextureChunk(&noiseTextures[0], apFile);
            break;
        case kNAM3:
            TESTexture_LoadTextureChunk(&noiseTextures[1], apFile);
            break;
        case kNAM4:
            TESTexture_LoadTextureChunk(&noiseTextures[2], apFile);
            break;
        case kNAM0: {
            NiPoint3 fread;
            TESFile_GetChunkData_uint(apFile, &fread, sizeof(fread));
            kLinearVelocity.x = fread.x;
            kLinearVelocity.y = fread.y;
            kLinearVelocity.z = fread.z;
            break;
        }
        case kNAM1: {
            NiPoint3 fread;
            TESFile_GetChunkData_uint(apFile, &fread, sizeof(fread));
            kAngularVelocity.x = fread.x;
            kAngularVelocity.y = fread.y;
            kAngularVelocity.z = fread.z;
            break;
        }
        case kANAM:
            TESFile_GetChunkData_uint(apFile, &cAlpha, sizeof(cAlpha));
            break;
        case kFNAM:
            TESFile_GetChunkData_uint(apFile, &cFlags, sizeof(cFlags));
            break;
        case kTNAM: {
            uint32_t uitempint = 0;
            TESFile_GetChunkData_uint(apFile, &uitempint, sizeof(uitempint));
            pMaterialType = uitempint;
            break;
        }
        case kSNAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID));
            pWaterSound = formID;
            break;
        }
        case kINAM: {
            uint32_t formID = 0;
            TESFile_GetChunkData_uint(apFile, &formID, sizeof(formID));
            pImageSpace = formID;
            break;
        }
        case kXNAM: {
            uint32_t itempint = 0;
            TESFile_GetChunkData_uint(apFile, &itempint, sizeof(itempint));
            pConsumeSpell = itempint;
            break;
        }
        case kYNAM: {
            uint32_t itempint = 0;
            TESFile_GetChunkData_uint(apFile, &itempint, sizeof(itempint));
            pContactSpell = itempint;
            break;
        }
        case kGNAM: {
            uint32_t uiidArrayA[3];
            TESFile_GetChunkData_uint(apFile, uiidArrayA, sizeof(uiidArrayA));
            pWaterWeatherControl[0] = uiidArrayA[0];
            pWaterWeatherControl[1] = uiidArrayA[1];
            pWaterWeatherControl[2] = uiidArrayA[2];
            break;
        }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunkid = TESFile_GetTESChunk(apFile);
    }

    return true;
}
}   // namespace ns_TESWaterForm_Load

// @f4 0x14048a400  shared/tesforms/world/TESWaterForm.cpp:378
namespace ns_TESWaterForm_InitSpellItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char SpellItem_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESWaterForm_InitSpellItem(uint64_t self, uint64_t apSpell)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apSpell);
    uint32_t uitempInt = value1;
    if (value1 == 0) {
        return;
    }
    if (self == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(self, (static_cast<uint32_t>(apSpell) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&uitempInt), callResult1);
    const uint32_t value5 = uitempInt;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(SpellItem_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(apSpell) = callResult4;
}
}   // namespace ns_TESWaterForm_InitSpellItem

// @f4 0x14048a470  shared/tesforms/world/TESWaterForm.cpp:402
namespace ns_TESWaterForm_InitItemImpl {
struct PluginFile;
struct SoundDescriptor;

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class SpellItem : public TESForm {};
class TESImageSpace : public TESForm {};

PluginFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* id, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);
SoundDescriptor* BGSAudio_GetSoundDescriptor_uint(uint32_t id);
void TESForm_SetInitialized(TESForm* form, bool linked);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId)
        {
            TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};


struct WaterShaderData
{
    float MaxDepth;
    uint32_t ShallowWaterColor;
    uint32_t DeepWaterColor;
    float colorRanges[2];
    float depthAlphas[2];
    float alphaRanges[2];
    uint32_t UnderwaterFogColor;
    float underwaterFog[3];
    float normalMagnitudes[3];
    float ReflectionAmount;
    float FresnelAmount;
    float SurfaceEffectFalloff;
    float displacement[5];
    uint32_t ReflectionWaterColor;
    float sunSpecular[2];
    float sunSparkle[2];
    float interiorSpecular[3];
    float NoiseWindDirectionA[3];
    float NoiseWindSpeedA[3];
    float AmplitudeA[3];
    float UVScaleA[3];
    float NoiseFalloff[3];
    float SiltAmount;
    uint32_t LightSiltColor;
    uint32_t DarkSiltColor;
};

class TESWaterForm : public TESForm
{
public:
    void TESWaterForm_InitItemImpl();

    void* fullNameComponent;
    const char* fullName;
    uint64_t waterState30;
    uint64_t waterState38;
    uint64_t waterState40;
    uint64_t waterState48;
    uint64_t waterState50;
    uint64_t waterState58;
    uint64_t waterState60;
    TESTexture noiseTextures[3];
    uint32_t opacity;
    uint32_t surfaceFlags;
    FormLink<BGSMaterialType> material;
    FormLink<SoundDescriptor> ambientSound;
    WaterShaderData visuals;
    uint64_t waterState178;
    FormLink<TESWaterForm> variations[3];
    uint64_t waterState198;
    uint64_t waterState1A0;
    uint64_t waterState1A8;
    uint64_t waterState1B0;
    uint64_t waterState1B8;
    FormLink<SpellItem> consumeSpell;
    FormLink<SpellItem> contactSpell;
    uint64_t waterState1D0;
    uint64_t waterState1D8;
    uint64_t waterState1E0;
    uint64_t waterState1E8;
    uint64_t waterState1F0;
    uint64_t waterState1F8;
    uint64_t waterState200;
    FormLink<TESImageSpace> imageSpace;
};

// Resolve serialized water-form references after the plugins have loaded.
void TESWaterForm::TESWaterForm_InitItemImpl()
{
    const uint8_t linkStatus = static_cast<uint8_t>(iFormFlags >> 3);
    if (linkStatus & 1u)
        return;

    uint32_t uitempInt = ambientSound.id;
    if (uitempInt)
    {
        TESForm_AddCompileIndex(&uitempInt, TESForm_GetFile(this, -1));
        ambientSound.form = BGSAudio_GetSoundDescriptor_uint(uitempInt);
    }
    consumeSpell.Resolve(this);
    contactSpell.Resolve(this);
    imageSpace.Resolve(this, uitempInt);
    if (!imageSpace.form)
    {
        TESForm* pform = TESForm_GetFormByNumericID(0x167);
        if (pform && pform->cFormType == 0x5c)
            imageSpace.form = static_cast<TESImageSpace*>(pform);
    }

    FormLink<TESWaterForm>* variation = variations;
    for (size_t remaining = 3; remaining; --remaining, ++variation)
        variation->Resolve(this, uitempInt);

    material.Resolve(this, uitempInt);
    TESForm_SetInitialized(this, true);
}
}   // namespace ns_TESWaterForm_InitItemImpl

// @f4 0x14048a6c0  shared/tesforms/world/TESWaterForm.cpp:445
// src: PDB 1.10.155 name TESWaterForm::GetDangerous; description (ours): returns the field with the observed unsigned shift or mask applied.
uint32_t TESWaterForm_GetDangerous(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[153]) & 0x1;
}

// @f4 0x14048a6e0  shared/tesforms/world/TESWaterForm.cpp:452
// src: PDB 1.10.155 name TESWaterForm::SetDangerous; description (ours): sets or clears one field bit according to the requested state.
struct TESWaterForm
{
    char pad0[0x99];
    unsigned char cFlags; // +0x99
};

void TESWaterForm_SetDangerous(uint8_t* fields, bool enabled) {
    if (enabled) {
        reinterpret_cast<TESWaterForm*>(fields)->cFlags |= 0x1;
    } else {
        reinterpret_cast<TESWaterForm*>(fields)->cFlags &= ~0x1;
    }
}

// @f4 0x14048a700  shared/tesforms/world/TESWaterForm.cpp:462
// An object with packed flags at +0x99.  src: reasoned name
struct Flags {
    char unknown000[0x99];
    uint8_t cFlags;

    uint32_t TESWaterForm_GetSoundDirectional() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::TESWaterForm_GetSoundDirectional() const
{
    return (cFlags >> 2) & 1;
}

// @f4 0x14048a720  shared/tesforms/world/TESWaterForm.cpp:469
// src: PDB 1.10.155 name TESWaterForm::SetSoundDirectional; description (ours): sets or clears one field bit according to the requested state.
void TESWaterForm_SetSoundDirectional(uint8_t* fields, bool enabled) {
    if (enabled) {
        reinterpret_cast<TESWaterForm*>(fields)->cFlags |= 0x4;
    } else {
        reinterpret_cast<TESWaterForm*>(fields)->cFlags &= ~0x4;
    }
}

// @f4 0x14048a740  shared/tesforms/world/TESWaterForm.cpp:479
int BSFixedString_QLength(uint8_t* object);

int TESWaterForm_GetNoiseTextureNameLength(uint8_t* object, uint32_t index)
{
    switch (index)
    {
    case 0:
        return BSFixedString_QLength(object + 0x70);
    case 1:
        return BSFixedString_QLength(object + 0x80);
    case 2:
        return BSFixedString_QLength(object + 0x90);
    }
    return 0;
}

// @f4 0x14048a780  shared/tesforms/world/TESWaterForm.cpp:499
#ifdef __clang__
// Texture requests consume the string address, not a 32-bit string ID.
const char* BSFixedString_QString(uint8_t*)
    __asm__("?BSFixedString_QString@ns_TESWaterForm_GetNoiseTextureName@@YAHPEAE@Z");
const char* TESWaterForm_GetNoiseTextureName(uint8_t*, uint32_t)
    __asm__("?TESWaterForm_GetNoiseTextureName@@YAHPEAEI@Z");
const char* TESWaterForm_GetNoiseTextureName(uint8_t* object, uint32_t index)
#else
int BSFixedString_QString(uint8_t* object);

int TESWaterForm_GetNoiseTextureName(uint8_t* object, uint32_t index)
#endif
{
    switch (index)
    {
    case 0:
        return BSFixedString_QString(object + 0x70);
    case 1:
        return BSFixedString_QString(object + 0x80);
    case 2:
        return BSFixedString_QString(object + 0x90);
    }
    return 0;
}

// @f4 0x14048a7c0  shared/tesforms/world/TESWaterForm.cpp:519
namespace ns_TESWaterForm_SetNoiseTextureName {





class TESTexture : public BaseFormComponent {
public:
    void SetTextureName(const char* apTexture) {
        const uint32_t previousContext = etMemContextS;
        etMemContextS = 98;
        TextureName = apTexture;
        etMemContextS = previousContext;
    }
private:
    BSFixedString TextureName; // name is a guess
};

class TESWaterForm : public TESForm, public TESFullName {
public:
    void SetNoiseTextureName(unsigned int auiWhich, const char* apTexture);
private:
    bool bNeedUpdate;
    NiColorA fTexScroll0;
    NiColorA fTexScroll1;
    NiColorA fTexScroll2;
    TESTexture NoiseTexture0;
    TESTexture NoiseTexture1;
    TESTexture NoiseTexture2;
};

// src: PC_PDB_2019 0x14048a7c0
void TESWaterForm::SetNoiseTextureName(unsigned int auiWhich, const char* apTexture)
{
    switch (auiWhich) {
    case 0:
        NoiseTexture0.SetTextureName(apTexture);
        break;
    case 1:
        NoiseTexture1.SetTextureName(apTexture);
        break;
    case 2:
        NoiseTexture2.SetTextureName(apTexture);
        break;
    }
}
}   // namespace ns_TESWaterForm_SetNoiseTextureName

// @f4 0x14048a990  shared/tesforms/world/TESWaterForm.cpp:579
namespace ns_TESWaterForm_GetProceduralWater {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct TESWaterForm;
struct TESObjectACTI;

TESObjectACTI* TESObjectACTI_ctor(TESObjectACTI* data);
void TESForm_SetTemporary(TESObjectACTI* data);

// Data block created on demand for an object (0x148 bytes, game heap).
struct TESObjectACTI
{
    uint8_t pad000[0x138];
    TESWaterForm* pWaterForm;  // 0x138
    uint16_t uiFlags;         // 0x140
    uint8_t pad142[6];

};

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct TESWaterForm
{
    uint8_t pad000[0x1e8];
    TESObjectACTI* pPlaceableAutoWater;  // 0x1e8

    TESObjectACTI* TESWaterForm_GetProceduralWater();
};

// Returns the object's attached data, creating and initializing it on first use.
TESObjectACTI* TESWaterForm::TESWaterForm_GetProceduralWater()
{
    if (!pPlaceableAutoWater)
    {
        TESObjectACTI* memory = (TESObjectACTI*)GameHeapAllocate(sizeof(TESObjectACTI));
        pPlaceableAutoWater = memory ? TESObjectACTI_ctor(memory) : 0;
        TESForm_SetTemporary(pPlaceableAutoWater);
        pPlaceableAutoWater->uiFlags |= 4;
        pPlaceableAutoWater->pWaterForm = this;
    }
    return pPlaceableAutoWater;
}
}   // namespace ns_TESWaterForm_GetProceduralWater

// @f4 0x14048aad0  shared/tesforms/world/TESWaterForm.cpp:643
namespace ns_TESWaterForm_UpdateWaterMaterial {
struct WaterShaderData
{
    float MaxDepth;
    uint32_t ShallowWaterColor;
    uint32_t DeepWaterColor;
    float ShallowFogColorRange;
    float DeepFogColorRange;
    float ShallowAlpha;
    float DeepAlpha;
    float ShallowFogAlphaRange;
    float DeepFogAlphaRange;
    uint32_t UnderwaterFogColor;
    uint8_t unusedDisplacementData[0xC];
    float NormalMagnitude;
    float NormalFalloffShallow;
    float NormalFalloffDeep;
    float ReflectionAmount;
    float FresnelAmount;
    float SurfaceEffectFalloff;
    uint8_t unusedNoiseData[0xC];
    float DisplacementDampener;
    uint8_t unusedShaderData[4];
    uint32_t ReflectionWaterColor;
    float SunSpecularPower;
    float SunSpecularMagnitude;
    float SunSparklePower;
    float SunSparkleMagnitude;
    uint8_t unusedFogData[8];
    float Shininess;
    uint8_t unusedLayerData[0x18];
    float AmplitudeA[3];
    float UVScaleA[3];
    float sparklePower;
    uint8_t unusedLightingData[8];
    float SiltAmount;
    uint32_t LightSiltColor;
    uint32_t DarkSiltColor;
    uint8_t SsrEnabled;
};

struct NiColorA
{
    float r, g, b, a;

    NiColorA(float aX, float aY, float aZ, float aW)
        : r(aX), g(aY), b(aZ), a(aW)
    {
    }

    static NiColorA FromPacked(uint32_t color, float alpha)
    {
        const float byteToUnit = 1.0f / 255.0f;
        return NiColorA(static_cast<uint8_t>(color) * byteToUnit,
                            static_cast<uint8_t>(static_cast<uint16_t>(color) >> 8) * byteToUnit,
                            static_cast<uint8_t>(color >> 16) * byteToUnit, alpha);
    }

    NiColorA Linearize() const
    {
        const float red = powf(r, 2.2f);
        const float green = powf(g, 2.2f);
        const float blue = powf(b, 2.2f);
        return NiColorA(red, green, blue, a);
    }
};

namespace
{
// The lower bound is also the fallback for an unordered comparison.
inline float Clamp(float value, float lower, float upper)
{
    if (!(value >= upper))
    {
        if (!(value >= lower))
            return lower;
    }
    else
    {
        value = upper;
    }
    return value;
}

inline float AtLeast(float value, float lower)
{
    if (!(value >= lower))
        value = lower;
    return value;
}
} // namespace

class BSWaterShaderMaterial
{
public:
    unsigned char baseMaterial[0x58];
    NiColorA kShallowColor;
    NiColorA kDeepColor;
    NiColorA kReflectionColor;
    NiColorA kUnderwaterFogColor;
    NiColorA kLightSiltColor;
    NiColorA kDarkSiltColor;
    NiColorA kVarAmounts;
    NiColorA kWaterParams;
    NiColorA kWaterParams2;
    NiColorA kWaterParams3;
    NiColorA kWaterParams4;
    unsigned char otherShaderParams[0x20];
    NiColorA kNormalsScale;
    NiColorA kNormalsAmplitude;
    unsigned char otherLayerParams[0x1a];
    uint8_t bUseSSR;
};

class TESWaterForm
{
public:
    void UpdateWaterMaterial(BSWaterShaderMaterial* material) const;

private:
    unsigned char baseForm[0x98];
    uint8_t cAlpha;
    unsigned char otherFormParams[0x17];
    WaterShaderData Data;
};

// src: PC_PDB_2019 0x14048aad0
void TESWaterForm::UpdateWaterMaterial(BSWaterShaderMaterial* apMaterial) const
{
    apMaterial->kShallowColor = NiColorA::FromPacked(Data.ShallowWaterColor, Data.SunSparklePower).Linearize();
    apMaterial->kDeepColor = NiColorA::FromPacked(Data.DeepWaterColor, Data.SunSpecularMagnitude).Linearize();
    apMaterial->kReflectionColor = NiColorA::FromPacked(Data.ReflectionWaterColor, 0.0f).Linearize();
    apMaterial->kUnderwaterFogColor = NiColorA::FromPacked(Data.UnderwaterFogColor, 0.0f).Linearize();
    apMaterial->kLightSiltColor =
        NiColorA::FromPacked(Data.LightSiltColor, Data.SiltAmount).Linearize();
    apMaterial->kDarkSiltColor = NiColorA::FromPacked(Data.DarkSiltColor, 0.0f).Linearize();

    apMaterial->kVarAmounts = NiColorA(Data.SunSpecularPower, Data.ReflectionAmount, cAlpha * 0.01f, 250.0f);

    const float specularPower = AtLeast(Data.MaxDepth, 1.0f);
    const float surfaceSpecularStrength = Data.SunSparkleMagnitude;
    const float sparklePower = Clamp(Data.sparklePower, 1.0f, 8191.0f);
    apMaterial->kWaterParams = NiColorA(sparklePower, 0.5f, surfaceSpecularStrength, specularPower);

    apMaterial->kWaterParams2 = NiColorA(Data.SurfaceEffectFalloff, Data.NormalMagnitude,
                                               Data.NormalFalloffShallow, Data.NormalFalloffDeep);
    apMaterial->kWaterParams3 = NiColorA(Data.ShallowFogAlphaRange, Data.DeepFogAlphaRange,
                                             Data.ShallowAlpha, Data.DeepAlpha);
    apMaterial->kWaterParams4 = NiColorA(Data.ShallowFogColorRange, Data.DeepFogColorRange,
                                               Data.FresnelAmount, Data.Shininess);
    apMaterial->kNormalsAmplitude =
        NiColorA(Data.AmplitudeA[0], Data.AmplitudeA[1], Data.AmplitudeA[2], Data.DisplacementDampener);
    apMaterial->kNormalsScale =
        NiColorA(Data.UVScaleA[0], Data.UVScaleA[1], Data.UVScaleA[2], 0.0f);
    apMaterial->bUseSSR = Data.SsrEnabled;
}
}   // namespace ns_TESWaterForm_UpdateWaterMaterial

// @f4 0x14048b080  shared/tesforms/world/TESWaterForm.cpp:700
extern "C" void BSMaterialManager_UnregisterMaterial(void* manager, void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;


extern "C" void TESWaterForm_SetWaterMaterial(void* self, RefCounted* value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    RefCounted* old = *reinterpret_cast<RefCounted**>(p + 0x1F8);
    if (old != value) {
        if (old != nullptr) {
            BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, old);
        }
        *reinterpret_cast<RefCounted**>(p + 0x1F8) = value;
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
    }
}

// @f4 0x14048b0d0  shared/tesforms/world/TESWaterForm.cpp:715
namespace ns_TESWaterForm_TryReleaseWaterMaterial {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern "C" void BSMaterialManager_UnregisterMaterial(void* self, void* ptr);

class BSWaterShaderMaterial;
struct TESWaterForm {
    uint8_t unk00[0x1f8];
    BSWaterShaderMaterial* pWaterShaderMaterial;
};

extern "C" void TESWaterForm_TryReleaseWaterMaterial(TESWaterForm* self)
{
    void* ptr = self->pWaterShaderMaterial;
    if (ptr != nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 8) == 1) {
        BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, ptr);
        self->pWaterShaderMaterial = nullptr;
    }
}
}   // namespace ns_TESWaterForm_TryReleaseWaterMaterial

// @f4 0x14048b110  shared/tesforms/world/TESWaterForm.cpp:625
struct ResultObject;

struct SourceObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual ResultObject* GetMagicCaster(int value);
};

struct ResultObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void CastSpellImmediate(void* target, int first, int second, float third, bool fourth, float fifth, void* sixth);
};

struct Owner
{
    uint8_t unknown000[0x1c0];
    void* unknown1c0;
};


bool TESWaterForm_Activate(Owner* owner, void* context, SourceObject* source)
{
    if (owner->unknown1c0 == NULL || source == NULL)
        return false;
    ResultObject* pmc = source->GetMagicCaster(3);
    if (pmc == NULL)
        return false;
    pmc->CastSpellImmediate(owner->unknown1c0, 0, 0, 1.0f, true, 0.0f, NULL);
    return true;
}

// @f4 0x14048b1a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWaterForm_lambda_b9636a3d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWaterForm_lambda_b9636a3d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWaterForm_lambda_b9636a3d_operator_call

// @f4 0x14048b220  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWaterForm_lambda_9794e00d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWaterForm_lambda_9794e00d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWaterForm_lambda_9794e00d_operator_call

// @f4 0x14048b2a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESWaterForm_lambda_f7abc91d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESWaterForm_lambda_f7abc91d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESWaterForm_lambda_f7abc91d_operator_call

// @f4 0x14048b330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWaterForm_lambda_65b077ff_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESWaterForm_lambda_65b077ff_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESWaterForm_lambda_65b077ff_operator_call

// @f4 0x14048b380  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWaterForm_lambda_65b077ff_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x14048b400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWaterForm_lambda_d88537a3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESWaterForm_lambda_d88537a3_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWaterForm_lambda_d88537a3_operator_call

// @f4 0x14048b420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWaterForm_lambda_d88537a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESWaterForm_lambda_d88537a3_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESWaterForm_lambda_d88537a3_helper_func_cdecl

// @f4 0x14048b450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWaterForm_lambda_42b07610_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESWaterForm_lambda_42b07610_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESWaterForm_lambda_42b07610_operator_call

// @f4 0x14048b4a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESWaterForm_lambda_42b07610_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESWaterForm_lambda_42b07610_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESWaterForm_lambda_42b07610_helper_func_cdecl

// @f4 0x14048b5e0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialType_DEFINED")
namespace ns_TESForm_InitItemTT_BGSMaterialType {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialType_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialType_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSMaterialType(FormReference<BGSMaterialType>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSMaterialType*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSMaterialType
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialType_DEFINED")

// @f4 0x14048b660  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESImageSpace_DEFINED")
namespace ns_TESForm_InitItemTT_TESImageSpace {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESImageSpace_DEFINED
#define F4_FORM_REFERENCE_TESImageSpace_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESImageSpace(FormReference<TESImageSpace>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESImageSpace*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_TESImageSpace
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESImageSpace_DEFINED")

// @f4 0x14048b6e0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESWaterForm_87_ctor {
class TESWaterForm;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWaterForm, 87>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(87, this);
}
}   // namespace ns_ConcreteFormFactory_TESWaterForm_87_ctor

// @f4 0x14048b750  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESWaterForm_87_dtor {
class TESWaterForm;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(87);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESWaterForm_87_dtor

// @f4 0x14048b7b0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMaterialType_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMaterialType.
BGSMaterialType* TESForm_DefaultFormIDResolver_BGSMaterialType_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSMaterialType*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMaterialType_operator_call

// @f4 0x14048b7e0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESImageSpace_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESImageSpace.
TESImageSpace* TESForm_DefaultFormIDResolver_TESImageSpace_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESImageSpace*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESImageSpace_operator_call

// @f4 0x14048b820
namespace ns_ConcreteFormFactory_TESWaterForm_87_scalar_deleting_dtor {
struct WaterFormFactory
{
    const void* vtable;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const ConcreteFormFactory_TESWaterForm_87_vftable[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(WaterFormFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

WaterFormFactory* ConcreteFormFactory_TESWaterForm_87_scalar_deleting_dtor(WaterFormFactory* factory, uint32_t deleteFlags)
{
    const uint8_t waterFormType = 0x57;
    factory->vtable = ConcreteFormFactory_TESWaterForm_87_vftable;
    IFormFactory_UnregisterFormFactory(waterFormType);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESWaterForm_87_scalar_deleting_dtor

// @f4 0x14048b890
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESWaterForm;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESWaterForm, 87>* ConcreteObjectFormFactory_TESWaterForm_87_29_7_scalar_deleting_dtor(ConcreteFormFactory<TESWaterForm, 87>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESWaterForm, 87>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14048b900
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESWaterForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESWaterForm_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESWaterForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14048b960  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESWaterForm_87_Create {
class MemoryManager;
class TESWaterForm;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWaterForm* TESWaterForm_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWaterForm, static_cast<ENUM_FORM_ID>(87)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWaterForm* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWaterForm* ConcreteFormFactory<TESWaterForm, static_cast<ENUM_FORM_ID>(87)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x228;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESWaterForm_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESWaterForm_87_Create

// @f4 0x14048b9b0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESWaterForm_87_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWaterFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(WATR_ID);
}
}   // namespace ns_ConcreteFormFactory_TESWaterForm_87_GetFormID

// @f4 0x14048b9c0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESWaterForm_87_GetFormName {
struct ConcreteFormFactory_TESWaterForm_87 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_TESWaterForm_87_GetFormName(ConcreteFormFactory_TESWaterForm_87* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_TESWaterForm_87_GetFormName

// @f4 0x14048b9d0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWaterFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(CATEGORY_WORLDDATA);
}
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_GetObjectCategory

// @f4 0x14048b9e0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_GetObjectName {
struct ConcreteObjectFormFactory_TESWaterForm_87_29_7 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_TESWaterForm_87_29_7_GetObjectName(ConcreteObjectFormFactory_TESWaterForm_87_29_7* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_TESWaterForm_87_29_7_GetObjectName

// @f4 0x14048b9f0  shared/formcomponents/TESForm.h:234
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectType.
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWaterForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE ConcreteObjectFormFactory_TESWaterForm_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1d);
}

// @f4 0x14048ba00  bssystem/BSBasicStreamer.h:248
// BSStreamer_BaseT_BSStreamer_ScrapAllocator_InBuffer: the difference of two 32-bit words at the head of a block,
// the second sitting 0x10 bytes ahead of the first.
int BSStreamer_BaseT_BSStreamer_ScrapAllocator_InBuffer(uint32_t* block) { return block[4] - block[0]; }

// @f4 0x14048ba10  gamebryo/corelibs/nimain/NiColor.inl:307
float powf_2(float, float);


uint64_t NiColorA_Linearize(NiColorA* arg1, uint64_t arg2)
{
    const float value1 = 2.2f;
    const float value2 = arg1->r;
    const float callResult1 = powf_2(value2, value1);
    const float value4 = 2.2f;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = arg1->g;
    const float callResult2 = powf_2(value6, value4);
    const float value8 = 2.2f;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = arg1->b;
    const float callResult3 = powf_2(value10, value8);
    const uint32_t value12 = *reinterpret_cast<uint32_t*>(&arg1->a);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value12;
    return arg2;
}

// @f4 0x1429ce830  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWaterForm {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWaterForm();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWaterForm() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWaterForm);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESWaterForm

// @f4 0x1429ce860  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESWaterForm()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ce870  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWaterForm {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWaterForm();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWaterForm()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWaterForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWaterForm

// @f4 0x1429ce880  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm

// @f4 0x1429ce890  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm

// @f4 0x1429ce8a0  shared/tesforms/world/TESWaterForm.cpp:71


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESWaterForm_iWaterNoiseResolution;   // INISetting "iWaterNoiseResolution:Water"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESWaterForm_iWaterNoiseResolution();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWaterNoiseResolution:Water": registers it with the INISettingCollection.
// src: STRING "iWaterNoiseResolution:Water" (the key of the setting at TESWaterForm_iWaterNoiseResolution)
void InitINISetting_iWaterNoiseResolution_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESWaterForm_iWaterNoiseResolution);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESWaterForm_iWaterNoiseResolution);
}

// @f4 0x1429ce900  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESWaterForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESWaterForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESWaterForm, 0);
}

// @f4 0x1429ce910  shared/tesforms/world/TESWaterForm.cpp:66
namespace ns_init_sWaterTypeFactory {
extern void* sWaterTypeFactory;
extern void* ConcreteObjectFormFactory_TESWaterForm_87_29_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sWaterTypeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sWaterTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x57, &sWaterTypeFactory);
	sWaterTypeFactory = ConcreteObjectFormFactory_TESWaterForm_87_29_7_vftable;
	atexit_atonexit(atexit_sWaterTypeFactory);
}
}   // namespace ns_init_sWaterTypeFactory

// @f4 0x142b6abf0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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

// @f4 0x142b6ac50
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESWaterForm()
{
}

// @f4 0x142b6ac60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESWaterForm

// @f4 0x142b6ac70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESWaterForm

// @f4 0x142b6ac80
namespace ns_atexit_TESWaterForm_iWaterNoiseResolution {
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
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "iWaterNoiseResolution:Water".
extern SettingT<INISettingCollection> TESWaterForm_iWaterNoiseResolution;

// Exit-time destructor of the INI setting "iWaterNoiseResolution:Water".  src: STRING "iWaterNoiseResolution:Water" (the setting's key)
void DestroyINISetting_iWaterNoiseResolution_Water()
{
    TESWaterForm_iWaterNoiseResolution.~SettingT();
}
}   // namespace ns_atexit_TESWaterForm_iWaterNoiseResolution

// @f4 0x14048aa30  shared/tesforms/world/TESWaterForm.cpp:602
namespace ns_TESWaterForm_GetPlaceableLODWater {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned size, unsigned align, bool zeroed);  // MemoryManager::Allocate  // src: PDB 1.10.155
struct TESWaterForm;  // src: PDB 1.10.155
struct TESObjectACTI* TESObjectACTI_ctor(struct TESObjectACTI* self);  // TESObjectACTI::TESObjectACTI  // src: PDB 1.10.155
void TESForm_SetTemporary(struct TESForm* self);  // TESForm::SetTemporary  // src: PDB 1.10.155

// Only the fields touched here are modelled; bases and other members are padding.  // src: PDB 1.10.155
struct TESObjectACTI
{
    uint8_t pad[0x138];
    TESWaterForm* pWaterForm;  // +0x138
    uint16_t uiFlags;          // +0x140
};

struct TESWaterForm
{
    uint8_t pad[0x1f0];
    TESObjectACTI* pPlaceableLODWater;  // +0x1f0
    TESObjectACTI* GetPlaceableLODWater();
};

// TESWaterForm::GetPlaceableLODWater  // src: PDB 1.10.155
TESObjectACTI* TESWaterForm::GetPlaceableLODWater()
{
    if (this->pPlaceableLODWater == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        TESObjectACTI* placeable = (TESObjectACTI*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x148, 0, false);
        if (placeable != nullptr)
            placeable = TESObjectACTI_ctor(placeable);

        this->pPlaceableLODWater = placeable;
        TESForm_SetTemporary((struct TESForm*)placeable);
        this->pPlaceableLODWater->uiFlags |= 8u;
        this->pPlaceableLODWater->pWaterForm = this;
    }

    return this->pPlaceableLODWater;
}
}   // namespace ns_TESWaterForm_GetPlaceableLODWater
