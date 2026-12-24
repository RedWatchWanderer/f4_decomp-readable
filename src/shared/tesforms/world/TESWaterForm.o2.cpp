// Functions of shared/tesforms/world/TESWaterForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1404883f0
namespace ns_lambda_3763db3e_ctor_TESWaterForm {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_TESWaterForm(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_TESWaterForm

// @f4 0x140488410
namespace ns_lambda_3763db3e_operator_call_TESWaterForm {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_TESWaterForm(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_TESWaterForm(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_TESWaterForm

// @f4 0x140488450
namespace ns_WaterShaderData_ctor {
void WaterShaderData_Initialize(void* apThis);

void* WaterShaderData_ctor(void* apThis)
{
	WaterShaderData_Initialize(apThis);
	return apThis;
}
}   // namespace ns_WaterShaderData_ctor

// @f4 0x140488470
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

// @f4 0x1404885d0
namespace ns_WaterShaderData_LoadFrom {
struct WaterVisualData {
    float depthAmount;
    uint32_t shallowColor;
    uint32_t deepColor;
    float shallowColorRange;
    float deepColorRange;
    float shallowAlpha;
    float deepAlpha;
    float shallowAlphaRange;
    float deepAlphaRange;
    uint32_t underwaterColor;
    float underwaterFogAmount;
    float underwaterFogNear;
    float underwaterFogFar;
    float normalMagnitude;
    float shallowNormalFalloff;
    float deepNormalFalloff;
    float reflectivity;
    float fresnel;
    float surfaceEffectFalloff;
    float displacementForce;
    float displacementVelocity;
    float displacementFalloff;
    float displacementDamping;
    float displacementStartSize;
    uint32_t reflectionColor;
    float sunSpecularPower;
    float sunSpecularMagnitude;
    float sunSparklePower;
    float sunSparkleMagnitude;
    float interiorSpecularRadius;
    float interiorSpecularBrightness;
    float interiorSpecularPower;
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
    float siltAmount;
    uint32_t siltLightColor;
    uint32_t siltDarkColor;
    uint8_t screenSpaceReflections;
};

struct WaterRecordReader {
    const uint8_t* buffer;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t formVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *cursor;
            ++cursor;
        }
    }

    void Skip(size_t count)
    {
        cursor += count;
    }

    bool HasData() const
    {
        return static_cast<uint32_t>(cursor - buffer) < size;
    }
};

void WaterShaderData_LoadFrom(WaterVisualData* water, WaterRecordReader& reader)
{
    if (reader.formVersion < 120) {
        reader.Skip(16);
        reader.Read(water->sunSpecularPower);
        reader.Read(water->reflectivity);
        reader.Read(water->fresnel);
        reader.Skip(12);
        reader.Read(water->shallowColor);
        reader.Read(water->deepColor);
        reader.Read(water->reflectionColor);
        // Skip the two-byte legacy header and its 22-byte payload.
        const uint8_t* legacyCursor = reader.cursor;
        for (size_t byte = 0; byte < sizeof(uint16_t); ++byte) {
            reader.cursor = ++legacyCursor;
        }
        reader.cursor = legacyCursor + 22;
        reader.Read(water->displacementForce);
        reader.Read(water->displacementVelocity);
        reader.Read(water->displacementFalloff);
        reader.Read(water->displacementDamping);
        reader.Read(water->displacementStartSize);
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
        reader.Read(water->underwaterFogAmount);
        reader.Read(water->underwaterFogNear);
        reader.Read(water->underwaterFogFar);
        reader.Skip(4);
        reader.Read(water->interiorSpecularPower);
        reader.Skip(4);
        reader.Read(water->interiorSpecularRadius);
        reader.Read(water->interiorSpecularBrightness);
        reader.Read(water->layer1UvScale);
        reader.Read(water->layer2UvScale);
        reader.Read(water->layer3UvScale);
        reader.Read(water->layer1Amplitude);
        reader.Read(water->layer2Amplitude);
        reader.Read(water->layer3Amplitude);
        reader.Skip(4);
        reader.Read(water->sunSparkleMagnitude);
        reader.Read(water->sunSpecularMagnitude);
        reader.Skip(16);
        reader.Read(water->sunSparklePower);
        return;
    }

    reader.Read(water->depthAmount);
    reader.Read(water->shallowColor);
    reader.Read(water->deepColor);
    reader.Read(water->shallowColorRange);
    reader.Read(water->deepColorRange);
    reader.Read(water->shallowAlpha);
    reader.Read(water->deepAlpha);
    reader.Read(water->shallowAlphaRange);
    reader.Read(water->deepAlphaRange);
    reader.Read(water->underwaterColor);
    reader.Read(water->underwaterFogAmount);
    reader.Read(water->underwaterFogNear);
    reader.Read(water->underwaterFogFar);
    reader.Read(water->normalMagnitude);
    reader.Read(water->shallowNormalFalloff);
    reader.Read(water->deepNormalFalloff);
    reader.Read(water->reflectivity);
    reader.Read(water->fresnel);
    reader.Read(water->surfaceEffectFalloff);
    reader.Read(water->displacementForce);
    reader.Read(water->displacementVelocity);
    reader.Read(water->displacementFalloff);
    reader.Read(water->displacementDamping);
    reader.Read(water->displacementStartSize);
    reader.Read(water->reflectionColor);
    reader.Read(water->sunSpecularPower);
    reader.Read(water->sunSpecularMagnitude);
    reader.Read(water->sunSparklePower);
    reader.Read(water->sunSparkleMagnitude);
    reader.Read(water->interiorSpecularRadius);
    reader.Read(water->interiorSpecularBrightness);
    reader.Read(water->interiorSpecularPower);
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
        reader.Read(water->siltAmount);
        reader.Read(water->siltLightColor);
        reader.Read(water->siltDarkColor);
        if (reader.HasData())
            reader.Read(water->screenSpaceReflections);
    }
}
}   // namespace ns_WaterShaderData_LoadFrom
