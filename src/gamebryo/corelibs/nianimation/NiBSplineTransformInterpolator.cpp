// Functions of gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "shared/NiQuaternion.h"
#include "types/NiBSplineTransformInterpolator.h"
#include "types/NiQuatTransform.h"
#include "types/NiBSplineData.h"
#include "types/NiRTTI.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c393a0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:240
// src: FNV derived clone member-copy reference; target eleven dword fields with unresolved semantic types.
struct NiCloningProcess;struct Object{void* field0;void* field8;void* field10;void* field18;void* m_spData;void* m_spBasisData;float m_kTransformValue_m_kTranslate_x;float m_kTransformValue_m_kTranslate_y;float m_kTransformValue_m_kTranslate_z;float m_kTransformValue_m_kRotate_m_fW;float m_kTransformValue_m_kRotate_m_fX;float m_kTransformValue_m_kRotate_m_fY;float m_kTransformValue_m_kRotate_m_fZ;float m_kTransformValue_m_fScale;unsigned m_kTransCPHandle;unsigned m_kRotCPHandle;unsigned m_kScaleCPHandle;void NiBSplineInterpolator_CopyMembers(Object*,NiCloningProcess&);void NiBSplineTransformInterpolator_CopyMembers(Object*,NiCloningProcess&);};
void Object::NiBSplineTransformInterpolator_CopyMembers(Object* pkDest,NiCloningProcess& kCloning){NiBSplineInterpolator_CopyMembers(pkDest,kCloning);pkDest->m_kTransformValue_m_kTranslate_x=m_kTransformValue_m_kTranslate_x;pkDest->m_kTransformValue_m_kTranslate_y=m_kTransformValue_m_kTranslate_y;pkDest->m_kTransformValue_m_kTranslate_z=m_kTransformValue_m_kTranslate_z;pkDest->m_kTransformValue_m_kRotate_m_fW=m_kTransformValue_m_kRotate_m_fW;pkDest->m_kTransformValue_m_kRotate_m_fX=m_kTransformValue_m_kRotate_m_fX;pkDest->m_kTransformValue_m_kRotate_m_fY=m_kTransformValue_m_kRotate_m_fY;pkDest->m_kTransformValue_m_kRotate_m_fZ=m_kTransformValue_m_kRotate_m_fZ;pkDest->m_kTransformValue_m_fScale=m_kTransformValue_m_fScale;pkDest->m_kTransCPHandle=m_kTransCPHandle;pkDest->m_kRotCPHandle=m_kRotCPHandle;pkDest->m_kScaleCPHandle=m_kScaleCPHandle;}

// @f4 0x141c39410  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:257
extern "C" void NiBSplineInterpolator_LoadBinary(void* self);
extern "C" void NiQuatTransform_LoadBinary(void* self, void* param);

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* (*func28)(void* self, void* dest, uint32_t size);
};

struct Stream {
    void* vtable;
    uint64_t m_uiAbsoluteCurrentPos;
};

struct Reader {
    uint8_t unk000[0x398];
    Stream* m_pkIstr;
};

struct Target {
    uint8_t unk00[0x30];
    uint8_t unk30[0x20];
    uint32_t m_kTransCPHandle;
    uint32_t m_kRotCPHandle;
    uint32_t m_kScaleCPHandle;
};

extern "C" void NiBSplineTransformInterpolator_LoadBinary(Target* self, Reader* reader)
{
    NiBSplineInterpolator_LoadBinary(self);
    NiQuatTransform_LoadBinary(reinterpret_cast<uint8_t*>(self) + 0x30, reader);

    Stream* stream = reader->m_pkIstr;
    VTable* vtbl = reinterpret_cast<VTable*>(stream->vtable);
    void* result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x50, 4);
    stream->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(result);

    stream = reader->m_pkIstr;
    vtbl = reinterpret_cast<VTable*>(stream->vtable);
    result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x54, 4);
    stream->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(result);

    stream = reader->m_pkIstr;
    vtbl = reinterpret_cast<VTable*>(stream->vtable);
    result = vtbl->func28(stream, reinterpret_cast<uint8_t*>(self) + 0x58, 4);
    stream->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(result);
}

// @f4 0x141c394b0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:268
void NiBSplineInterpolator_LinkObject();

void NiBSplineTransformInterpolator_LinkObject(void)
{
    NiBSplineInterpolator_LinkObject();
    return;
}

// @f4 0x141c394c0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:273
unsigned char NiBSplineInterpolator_RegisterStreamables();

bool NiBSplineTransformInterpolator_RegisterStreamables()
{
    unsigned char result = NiBSplineInterpolator_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c394e0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:283
// src: modding community (NiBinaryStream: DoRead is slot 5, DoWrite slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t DoWrite(const void* buffer, size_t bytes);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* m_pkIstr;    // 398
    SplineBinaryStream* m_pkOstr;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.m_pkOstr;
    reinterpret_cast<NiBinaryStream*>(output)->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineTransformInterpolator@@); the fields this function streams
struct NiBSplineTransformInterpolatorStreamView {
    uint8_t unk00[0x30];
    uint8_t m_kTransformValue[0x20];   // 30 (an NiQuatTransform)
    uint32_t m_kTransCPHandle;  // 50
    uint32_t m_kRotCPHandle;     // 54
    uint32_t m_kScaleCPHandle;        // 58
};

void NiBSplineInterpolator_SaveBinary(NiBSplineTransformInterpolatorStreamView* interpolator, SplineStream& stream);  // NiBSplineInterpolator::SaveBinary
void NiQuatTransform_SaveBinary(void* transform, SplineStream& stream);                                         // NiQuatTransform::SaveBinary

// src: RTTI (slot 30 of NiBSplineTransformInterpolator's vtable) and Gamebryo
// (NiBSplineTransformInterpolator::SaveBinary): the base interpolator, the transform, then the three control-point
// handles.
void SaveBinary(NiBSplineTransformInterpolatorStreamView* interpolator, SplineStream& kStream)
{
    NiBSplineInterpolator_SaveBinary(interpolator, kStream);
    NiQuatTransform_SaveBinary(interpolator->m_kTransformValue, kStream);
    SplineSaveBinary(kStream, interpolator->m_kTransCPHandle);
    SplineSaveBinary(kStream, interpolator->m_kRotCPHandle);
    SplineSaveBinary(kStream, interpolator->m_kScaleCPHandle);
}

// @f4 0x141c39580  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:293
namespace ns_NiBSplineTransformInterpolator_IsEqual {
struct NiQuatTransform {
    unsigned __int64 unk00, unk08, unk10, unk18;
    bool NiQuatTransform_operator_ne(NiQuatTransform* other);
};
struct NiBSplineTransformInterpolator {
    unsigned __int64 unk00, unk08, unk10, unk18, m_spData, m_spBasisData;
    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle, m_kRotCPHandle, m_kScaleCPHandle;
    bool NiBSplineInterpolator_IsEqual(NiBSplineTransformInterpolator* other);
    bool IsEqual(NiBSplineTransformInterpolator* other);
};
bool NiBSplineTransformInterpolator::IsEqual(NiBSplineTransformInterpolator* pkObject)
{
    if (NiBSplineInterpolator_IsEqual(pkObject) && !m_kTransformValue.NiQuatTransform_operator_ne(&pkObject->m_kTransformValue) &&
        pkObject->m_kTransCPHandle == m_kTransCPHandle && pkObject->m_kRotCPHandle == m_kRotCPHandle && pkObject->m_kScaleCPHandle == m_kScaleCPHandle)
        return true;
    return false;
}
}   // namespace ns_NiBSplineTransformInterpolator_IsEqual

// @f4 0x141c395f0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:253
namespace ns_NiBSplineTransformInterpolator_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class Created_NiBSplineTransformInterpolator_ctor_NiBSplineData {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    Created_NiBSplineTransformInterpolator_ctor_NiBSplineData(uint32_t a, uint32_t b, uint32_t c, uint32_t d, void* e) throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

Created_NiBSplineTransformInterpolator_ctor_NiBSplineData* NiBSplineTransformInterpolator_CreateObject()
{
    ContextSave context(0x74);
    Created_NiBSplineTransformInterpolator_ctor_NiBSplineData* result = new Created_NiBSplineTransformInterpolator_ctor_NiBSplineData(0, 0xffff, 0xffff, 0xffff, 0);
    context.Restore();
    return result;
}
}   // namespace ns_NiBSplineTransformInterpolator_CreateObject

// @f4 0x141c396a0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:30
namespace ns_NiBSplineTransformInterpolator_ctor_NiBSplineData {


extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE; // NiQuatTransform::INVALID_ROTATE
extern const float NiQuatTransform_INVALID_SCALE;        // NiQuatTransform::INVALID_SCALE

class NiQuatTransform
{
public:
	NiQuatTransform()
	{
		m_kTranslate = NiQuatTransform_INVALID_TRANSLATE;
		m_kRotate = NiQuatTransform_INVALID_ROTATE;
		m_fScale = NiQuatTransform_INVALID_SCALE;
	}

	NiPoint3 m_kTranslate;
	NiQuaternion m_kRotate;
	float m_fScale;
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator
{
public:
	virtual ~NiBSplineInterpolator();

protected:
	NiBSplineInterpolator(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData);

	char pad08[0x30 - 0x8];
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
	NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle,
		unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData);
	virtual ~NiBSplineTransformInterpolator();

protected:
	NiQuatTransform m_kTransformValue;
	unsigned int m_kTransCPHandle;
	unsigned int m_kRotCPHandle;
	unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c396a0 (Gamebryo NiBSplineTransformInterpolator.cpp)
NiBSplineTransformInterpolator::NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle,
	unsigned int kRotCPHandle, unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData)
	: NiBSplineInterpolator(pkData, pkBasisData), m_kTransCPHandle(kTransCPHandle), m_kRotCPHandle(kRotCPHandle),
	  m_kScaleCPHandle(kScaleCPHandle)
{
}
}   // namespace ns_NiBSplineTransformInterpolator_ctor_NiBSplineData

// @f4 0x141c39750  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:39
namespace ns_NiBSplineTransformInterpolator_ctor_NiQuatTransform {
struct NiBSplineTransformInterpolator;

void NiBSplineInterpolator_ctor(NiBSplineTransformInterpolator* interpolator, void* data, void* basisData); // base class constructor


// src: RTTI
struct NiBSplineTransformInterpolator
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiBSplineTransformInterpolator() {}
    virtual void unk00();

    NiBSplineTransformInterpolator* NiBSplineTransformInterpolator_ctor_NiQuatTransform(const NiQuatTransform& transform);

    uint8_t                 unk08[0x28];
    NiQuatTransform m_kTransformValue;       // 0x30
    uint32_t                handles[3];      // 0x50, translate, rotate, scale
};

// Constructor, written out by hand: a fixed pose with no spline channels.
NiBSplineTransformInterpolator* NiBSplineTransformInterpolator::NiBSplineTransformInterpolator_ctor_NiQuatTransform(const NiQuatTransform& kPoseValue)
{
    NiBSplineInterpolator_ctor(this, NULL, NULL);
    this->NiBSplineTransformInterpolator::NiBSplineTransformInterpolator();
    this->m_kTransformValue = kPoseValue;
    handles[0] = 0xFFFF;
    handles[1] = 0xFFFF;
    handles[2] = 0xFFFF;
    return this;
}
}   // namespace ns_NiBSplineTransformInterpolator_ctor_NiQuatTransform

// @f4 0x141c39a00  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:43
class NiBSplineCompTransformInterpolator;

bool NiBSplineTransformInterpolator_IsTransformValueSupported(const NiBSplineCompTransformInterpolator*)
{
    return true;
}

// @f4 0x141c39a10  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:169
namespace ns_NiBSplineTransformInterpolator_SetPoseTranslate {
struct NiQuatTransform {
    float x;
    float y;
    float z;

    NiQuatTransform& operator=(const NiQuatTransform& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct NiBSplineTransformInterpolator {
    char unk00[0x20];
    NiBSplineData* m_spData;              // 20
    char unk28[8];
    NiQuatTransform m_kTransformValue;   // 30
    char unk3c[0x14];
    unsigned int m_kTransCPHandle;      // 50
    void SetPoseTranslate(const NiQuatTransform* value);
};

// src: reasoned; stores the pose point and invalidates the cache when there is key data. Name unknown.
void NiBSplineTransformInterpolator::SetPoseTranslate(const NiQuatTransform* kTranslate)
{
    m_kTransformValue = *kTranslate;
    if (m_spData) {
        m_kTransCPHandle = 0xffff;
    }
}
}   // namespace ns_NiBSplineTransformInterpolator_SetPoseTranslate

// @f4 0x141c39a40  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:176
namespace ns_NiBSplineTransformInterpolator_SetPoseRotate {
struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    NiQuaternion& operator=(const NiQuaternion& other)
    {
        m_fW = other.m_fW;
        m_fX = other.m_fX;
        m_fY = other.m_fY;
        m_fZ = other.m_fZ;
        return *this;
    }
};

struct NiBSplineTransformInterpolator {
    char unk00[0x20];
    NiBSplineData* m_spData;              // 20
    char unk28[0x14];
    NiQuaternion m_kTransformValue_m_kRotate;   // 3c
    char unk4c[8];
    unsigned int m_kRotCPHandle;      // 54
    void SetPoseRotate(const NiQuaternion* value);
};

// src: reasoned; stores the pose colour and invalidates the cache when there is key data. Name unknown.
void NiBSplineTransformInterpolator::SetPoseRotate(const NiQuaternion* kRotate)
{
    m_kTransformValue_m_kRotate = *kRotate;
    if (m_spData) {
        m_kRotCPHandle = 0xffff;
    }
}
}   // namespace ns_NiBSplineTransformInterpolator_SetPoseRotate

// @f4 0x141c39a70  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:183
struct StandInStruct {
    uint8_t pad0[0x20];
    uint64_t m_spData;
    uint8_t pad28[0x24];
    float m_kTransformValue_m_fScale;
    uint8_t pad50[0x8];
    uint32_t m_kScaleCPHandle;
};

void NiBSplineTransformInterpolator_SetPoseScale(StandInStruct* obj, float value)
{
    float* slot = &obj->m_kTransformValue_m_fScale;
    *slot = value;
    if (obj->m_spData != 0)
    {
        obj->m_kScaleCPHandle = 0xffff;
    }
}

// @f4 0x141c39a90  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:190
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiBSplineTransformInterpolator_SetPoseValue {
#define NIPOINT3COPY_SPECIAL_MEMBERS


class NiQuatTransform
{
public:
    NiPoint3 GetTranslate() const { return m_kTranslate; }
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};


class NiBSplineInterpolator
{
protected:
    unsigned char pad_0000[0x20];
    NiBSplineData* m_spData;
    unsigned char pad_0028[8];
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
    void SetPoseValue(NiQuatTransform kPoseValue);

private:
    void SetPoseTranslate(NiPoint3 kTranslate)
    {
        m_kTransformValue.m_kTranslate = kTranslate;
        if (m_spData)
            m_kTransCPHandle = 0xffff;
    }

    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c39a90
void NiBSplineTransformInterpolator::SetPoseValue(NiQuatTransform kPoseValue)
{
    NiBSplineData** ppData = &m_spData;
    SetPoseTranslate(kPoseValue.GetTranslate());

    m_kTransformValue.m_kRotate = kPoseValue.m_kRotate;
    if (*ppData)
        m_kRotCPHandle = 0xffff;

    m_kTransformValue.m_fScale = kPoseValue.m_fScale;
    NiBSplineData* pkData = *ppData;
    if (pkData)
    {
        m_kScaleCPHandle = 0xffff;
        m_spData = 0;
        pkData->DecRefCount();
    }
}
}   // namespace ns_NiBSplineTransformInterpolator_SetPoseValue
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c39b40  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:48
class NiBSplineCompTransformInterpolator;

unsigned int NiBSplineTransformInterpolator_GetChannelCount(const NiBSplineCompTransformInterpolator*)
{
    return 3u;
}

// @f4 0x141c39b50  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:138
// The number of components a channel's values have: 3 (translation), 4 (rotation), 1 (scale), 0 for any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


uint32_t NiBSplineTransformInterpolator::GetDimension(uint16_t usChannel) const
{
    switch (usChannel)
    {
    case 0:
        return 3;
    case 1:
        return 4;
    case 2:
        return 1;
    default:
        return 0;
    }
}

// @f4 0x141c39b80  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:154
// The degree of a B-spline transform interpolator's curve on a channel: cubic (3) for translation, rotation and
// scale, 0 for any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



uint32_t NiBSplineTransformInterpolator::GetDegree(uint16_t usChannel) const
{
    switch (usChannel)
    {
    case 0:   // translation
        return 3;
    case 1:   // rotation
        return 3;
    case 2:   // scale
        return 3;
    default:
        return 0;
    }
}

// @f4 0x141c39c40  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:199
namespace ns_NiBSplineTransformInterpolator_GetControlHandle {
// The data handle of a channel: translation, rotation or scale for channels 0 to 2; 0xFFFF (none) for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiBSplineTransformInterpolator); the handles as the NIF format names them (src: nif.xml (NifTools),
// Translation Handle, Rotation Handle, Scale Handle).
class NiBSplineTransformInterpolator
{
public:
    virtual ~NiBSplineTransformInterpolator();
    uint32_t GetControlHandle(uint16_t channel) const;

    unsigned char unknown008[0x48];
    uint32_t m_kTransCPHandle;   // 050
    uint32_t m_kRotCPHandle;      // 054
    uint32_t m_kScaleCPHandle;         // 058
};

uint32_t NiBSplineTransformInterpolator::GetControlHandle(uint16_t usChannel) const
{
    switch (usChannel)
    {
    case 0:
        return m_kTransCPHandle;
    case 1:
        return m_kRotCPHandle;
    case 2:
        return m_kScaleCPHandle;
    default:
        return 0xFFFF;
    }
}
}   // namespace ns_NiBSplineTransformInterpolator_GetControlHandle

// @f4 0x141c39c70  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:216
namespace ns_NiBSplineTransformInterpolator_SetControlHandle {
// Sets the handle of one channel of a B-spline transform interpolator: 0 translation, 1 rotation, 2 scale; any
// other channel is ignored.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiBSplineTransformInterpolator); the handles as the NIF format names them (NifTools nif.xml).
class NiBSplineTransformInterpolator : public NiObject
{
public:
    void SetControlHandle(uint32_t handle, uint16_t channel);

    unsigned char unknown010[0x40];
    uint32_t m_kTransCPHandle;
    uint32_t m_kRotCPHandle;
    uint32_t m_kScaleCPHandle;
};

void NiBSplineTransformInterpolator::SetControlHandle(uint32_t kControlHandle, uint16_t usChannel)
{
    switch (usChannel)
    {
    case 0:
        m_kTransCPHandle = kControlHandle;
        break;
    case 1:
        m_kRotCPHandle = kControlHandle;
        break;
    case 2:
        m_kScaleCPHandle = kControlHandle;
        break;
    }
}
}   // namespace ns_NiBSplineTransformInterpolator_SetControlHandle

// @f4 0x141c39ca0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:253
void NiBSplineTransformInterpolator_CreateObject();

void CreateNS_NiBSplineTransformInterpolator_Create(void)
{
    NiBSplineTransformInterpolator_CreateObject();
    return;
}

// @f4 0x141c39cb0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBSplineInterpolator_dtor(void*, int);

void* NiBSplineTransformInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBSplineInterpolator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c39d10  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.h:25
namespace ns_NiBSplineTransformInterpolator_GetRTTI {
extern const NiRTTI NiBSplineTransformInterpolator_ms_RTTI;

class NiBSplineTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSplineTransformInterpolator::GetRTTI() const
{
    return &NiBSplineTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiBSplineTransformInterpolator_GetRTTI

// @f4 0x141c39d20  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.h:70
void NiInterpolator_Update();

void NiBSplineTransformInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c39d30  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.h:72
void NiInterpolator_Update_NiColorA();

void NiBSplineTransformInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c39d40  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.h:71
void NiInterpolator_Update_NiPoint3();

void NiBSplineTransformInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c39d50  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.h:73
void NiInterpolator_Update_NiQuaternion();

void NiBSplineTransformInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c39d60  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.h:69
void NiInterpolator_Update_bool();

void NiBSplineTransformInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1740  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSplineTransformInterpolator_ms_RTTI;
extern TypeInfo NiBSplineInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSplineTransformInterpolator type by name.  src: STRING "NiBSplineTransformInterpolator"
void init_NiBSplineTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBSplineTransformInterpolator_ms_RTTI, "NiBSplineTransformInterpolator", &NiBSplineInterpolator_ms_RTTI);
}
