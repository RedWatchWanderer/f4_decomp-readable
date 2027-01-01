// Functions of gamebryo/corelibs/nianimation/NiQuatTransform in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/NiQuaternion.h"
#include "types/NiStream.h"
#include "layout/NiBinaryStream.h"

// @f4 0x141c1c000  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:173
uint64_t NiPoint3_LoadBinary();
uint64_t NiQuaternion_LoadBinary(uint64_t, NiStream*);
class DispatchInterface141c1c000_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};

uint64_t NiQuatTransform_LoadBinary(uint64_t self, NiStream* kStream)
{
    NiPoint3_LoadBinary();
    NiQuaternion_LoadBinary(self + 0xc, kStream);
    layout::NiBinaryStream* value3 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c1c000_38*>(value3)->DoRead(self + 0x1c, 4);
    value3->m_uiAbsoluteCurrentPos = (value3->m_uiAbsoluteCurrentPos + callResult3);
    return callResult3;
}

// @f4 0x141c1c050  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:180
struct NiBinaryStream
{
    virtual ~NiBinaryStream();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void Tell();
    virtual void Write();
    virtual size_t Read(void* destination, uint32_t size);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct LoadContext
{
    uint8_t contextState[0x3a0];
    NiBinaryStream* m_pkOstr;
};

struct Position
{
    float x, y, z;
};


struct Transform
{
    Position m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

void NiPoint3_SaveBinary(Position* position, LoadContext* context);
void NiQuaternion_SaveBinary(NiQuaternion* rotation, LoadContext* context);

void NiQuatTransform_SaveBinary(Transform* transform, LoadContext* kStream)
{
    NiPoint3_SaveBinary(&transform->m_kTranslate, kStream);
    NiQuaternion_SaveBinary(&transform->m_kRotate, kStream);
    NiBinaryStream* stream = kStream->m_pkOstr;
    stream->m_uiAbsoluteCurrentPos += stream->Read(&transform->m_fScale, sizeof(transform->m_fScale));
}

// @f4 0x142af0930  gamebryo/corelibs/nianimation/NiQuatTransform.cpp:25
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" unsigned char NiQuatTransform_INVALID_ROTATE[];

extern "C" void NiQuaternion_ctor(void* object, float first, float second, float third, float fourth);

void init_NiQuatTransform_INVALID_ROTATE()
{
    float value = -FLT_MAX;
    NiQuaternion_ctor(NiQuatTransform_INVALID_ROTATE, value, value, value, value);
}
