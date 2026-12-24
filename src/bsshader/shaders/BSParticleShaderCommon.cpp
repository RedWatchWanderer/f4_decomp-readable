// Functions of bsshader/shaders/BSParticleShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291ba80
namespace ns_BSParticleShaderTechniques_GetString {
extern const char string_3557[];

const char* BSParticleShaderTechniques_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "Particles";
    case 1: return "ParticlesGryColor";
    case 2: return "ParticlesGryAlpha";
    case 3: return "ParticlesGryColorAlpha";
    case 4: return "EnvCubeSnow";
    case 5: return "EnvCubeRain";
    default: return string_3557;
    }
}
}   // namespace ns_BSParticleShaderTechniques_GetString

// @f4 0x14291bb00
namespace ns_BSParticleShaderVertexConstants_GetString {
extern const char string_2161[];  // "Velocity"
extern const char string_3495[];  // "WorldViewProj"
extern const char string_3514[];  // "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
extern const char string_3581[];  // "ScaleAdjust"
extern const char string_3624[];  // "fVars0"
extern const char string_3625[];  // "fVars1"
extern const char string_3626[];  // "fVars2"
extern const char string_3627[];  // "fVars3"
extern const char string_3628[];  // "fVars4"
extern const char string_3629[];  // "Color1"
extern const char string_3630[];  // "Color2"
extern const char string_3631[];  // "Color3"
extern const char string_3632[];  // "Acceleration"
extern const char string_3633[];  // "Wind"

// BSLightingShaderVertexConstants::GetString  // src: STRING "Add-your-constant-to-BSLightingShaderVertexConstants::GetString()"
const char* BSLightingShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0: return string_3495;
    case 1: return string_3624;
    case 2: return string_3625;
    case 3: return string_3626;
    case 4: return string_3627;
    case 5: return string_3628;
    case 6: return string_3629;
    case 7: return string_3630;
    case 8: return string_3631;
    case 9: return string_2161;
    case 10: return string_3632;
    case 11: return string_3581;
    case 12: return string_3633;
    default: return string_3514;
    }
}
}   // namespace ns_BSParticleShaderVertexConstants_GetString

// @f4 0x14291bbd0
namespace ns_BSParticleShaderVertexConstants_GetSize {
// src: reasoned name unknown; kept as the placeholder.
// Maps a 13-value kind to a category: kind 0 -> 4, kinds 1-12 -> 1, anything else -> 0.

uint32_t BSParticleShaderVertexConstants_GetSize(uint32_t kind)
{
    switch (kind)
    {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    case 8:
        return 1;
    case 9:
        return 1;
    case 10:
        return 1;
    case 11:
        return 1;
    case 12:
        return 1;
    default:
        return 0;
    }
}
}   // namespace ns_BSParticleShaderVertexConstants_GetSize

// @f4 0x14291bc40
namespace ns_BSParticleShaderPixelConstants_GetString {
// BSParticleShaderPixelConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSParticleShaderPixelConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "ColorScale";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}
}   // namespace ns_BSParticleShaderPixelConstants_GetString

// @f4 0x14291bc60
namespace ns_BSParticleShaderPixelConstants_GetSize {
// Returns 1 when the given value is zero, 0 otherwise.
int BSParticleShaderPixelConstants_GetSize(int value)
{
    return value == 0;
}
}   // namespace ns_BSParticleShaderPixelConstants_GetSize

// @f4 0x14291bc70
namespace ns_BSParticleShaderSamplers_GetString {
extern const char string_3558[];

// The name of texture slot index (0 "SourceTexture", 1 "GrayscaleTexture").
const char* BSParticleShaderSamplers_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "SourceTexture";
    case 1:
        return "GrayscaleTexture";
    }
    return string_3558;
}
}   // namespace ns_BSParticleShaderSamplers_GetString

// @f4 0x14291bca0
namespace ns_BSParticleShaderMacros_Get {
// A preprocessor define handed to the shader compiler (the layout of D3D_SHADER_MACRO): name and value.
struct ShaderMacro
{
	const char* m_name;        // 00
	const char* m_definition;  // 08

	ShaderMacro() {}
	ShaderMacro(const char* a_name, const char* a_definition) : m_name(a_name), m_definition(a_definition) {}
};

// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
// Fills the defines of one shader variant (1 to 5) and ends the list with an empty entry; returns the list.
ShaderMacro* BSParticleShaderMacros_Get(unsigned int a_variant, ShaderMacro* a_defines)
{
	unsigned int count = 0;
	switch (a_variant)
	{
	case 1:
		count = 1;
		a_defines[0].m_name = "GRAYSCALE_TO_COLOR";
		a_defines[0].m_definition = "";
		break;
	case 2:
		count = 1;
		a_defines[0].m_name = "GRAYSCALE_TO_ALPHA";
		a_defines[0].m_definition = "";
		break;
	case 3:
		a_defines[count].m_name = "GRAYSCALE_TO_COLOR";
		a_defines[count++].m_definition = "";
		a_defines[count].m_name = "GRAYSCALE_TO_ALPHA";
		a_defines[count++].m_definition = "";
		break;
	case 4:
		a_defines[count++] = ShaderMacro("ENVCUBE", "");
		a_defines[count++] = ShaderMacro("SNOW", "");
		break;
	case 5:
		a_defines[count++] = ShaderMacro("ENVCUBE", "");
		a_defines[count++] = ShaderMacro("RAIN", "");
		break;
	}
	a_defines[count].m_name = 0;
	a_defines[count].m_definition = 0;
	return a_defines;
}
}   // namespace ns_BSParticleShaderMacros_Get

// @f4 0x14291bdb0
namespace ns_BSParticleShaderMacros_GetVertexShaderID {
uint32_t BSParticleShaderMacros_GetVertexShaderID(uint32_t value)
{
    uint32_t result = value;
    if (value - 1 <= 2)
    {
        result = 0;
    }
    return result;
}
}   // namespace ns_BSParticleShaderMacros_GetVertexShaderID

// @f4 0x14291bdd0
namespace ns_BSParticleShaderMacros_GetPixelShaderID {
// Returns argument 1 unchanged.
int BSParticleShaderMacros_GetPixelShaderID(int value) { return value; }
}   // namespace ns_BSParticleShaderMacros_GetPixelShaderID

// @f4 0x14291bde0
namespace ns_BSParticleShaderMacros_GetShaderVersion {
// mov eax, 7. // src: reasoned name

int BSParticleShaderMacros_GetShaderVersion(void)
{
    return 7;
}
}   // namespace ns_BSParticleShaderMacros_GetShaderVersion

// @f4 0x14291cb80
namespace ns_Umbra_Thread_run_helper {
class Task {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
int Umbra_Thread_run_helper(Job* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
    return 0;
}
}   // namespace ns_Umbra_Thread_run_helper

// @f4 0x14291cfa0
namespace ns_Umbra_sha1Hash_helper {
// Builds the final padded block(s) of a 64-byte-block hash: the trailing bytes, a 0x80 marker, zero fill and the
// message length in bits as a big-endian 64-bit value. Returns the number of 64-byte blocks written.
size_t Umbra_sha1Hash_helper(const uint8_t* data, size_t length, uint8_t* out)
{
    size_t remaining = length & 0x3f;
    size_t extraBlock = remaining + 9 > 0x40;
    size_t blocks = extraBlock + 1;
    size_t padding = blocks * 0x40 - remaining - 9;
    const uint8_t* tail = data + (length & ~static_cast<size_t>(0x3f));
    while (remaining)
    {
        *out++ = *tail++;
        --remaining;
    }
    *out++ = 0x80;
    for (size_t i = 0; i < padding; ++i)
        *out++ = 0;
    uint64_t bits = length * 8;
    *out++ = static_cast<uint8_t>(bits >> 56);
    *out++ = static_cast<uint8_t>(bits >> 48);
    *out++ = static_cast<uint8_t>(bits >> 40);
    *out++ = static_cast<uint8_t>(bits >> 32);
    *out++ = static_cast<uint8_t>(bits >> 24);
    *out++ = static_cast<uint8_t>(bits >> 16);
    *out++ = static_cast<uint8_t>(bits >> 8);
    *out = static_cast<uint8_t>(bits);
    return blocks;
}
}   // namespace ns_Umbra_sha1Hash_helper
