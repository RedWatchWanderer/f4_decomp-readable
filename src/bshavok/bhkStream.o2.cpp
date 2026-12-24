// Functions of bshavok/bhkStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141dba100
namespace ns_bhkStream_SaveBinary_NiStream_hkQsTransformf {
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_82 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_be {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_dc {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_fa {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_118 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_136 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t bhkStream_SaveBinary_NiStream_hkQsTransformf(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_28*>(value1)->Invoke(arg2, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_46*>(value5)->Invoke(arg2 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_64*>(value9)->Invoke(arg2 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_82*>(value13)->Invoke(arg2 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_a0*>(value17)->Invoke(arg2 + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_be*>(value21)->Invoke(arg2 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_dc*>(value25)->Invoke(arg2 + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface_fa*>(value29)->Invoke(arg2 + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    const uint64_t value33 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface_118*>(value33)->Invoke(arg2 + 0x24, 4);
    *reinterpret_cast<uint64_t*>(value33 + 0x8) = (*reinterpret_cast<const uint64_t*>(value33 + 0x8) + callResult9);
    const uint64_t value37 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface_136*>(value37)->Invoke(arg2 + 0x28, 4);
    *reinterpret_cast<uint64_t*>(value37 + 0x8) = (*reinterpret_cast<const uint64_t*>(value37 + 0x8) + callResult10);
    return callResult10;
}
}   // namespace ns_bhkStream_SaveBinary_NiStream_hkQsTransformf

// @f4 0x141dba260
namespace ns_bhkStream_LoadBinary_NiStream_hkQsTransformf {
// src: PC_PDB_2019 0x141dba260
// void bhkStream::LoadBinary(NiStream& arStream, hkQsTransformf& arTransf) (BSHavok/bhkStream.cpp): reads a
// translation, a rotation quaternion and a scale (three, four and three floats) from the stream.

// src: RTTI (NiBinaryStream); virtual function names from Gamebryo
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 aiOffset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* apInfo);
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
        uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    unsigned __int64 uiAbsoluteCurrentPos;   // 08
};

// src: PC_PDB_2019 (NiStream, reduced)
class NiStream {
public:
    char pad000[0x398];
    NiBinaryStream* m_pkIstr;   // 398
};

// src: Gamebryo (NiStreamLoadBinary)
inline void NiStreamLoadBinary(NiStream& arStream, float& afValue)
{
    arStream.m_pkIstr->Read(&afValue, sizeof(float));
}

namespace bhkStream {
    void LoadBinary(NiStream& arStream, hkQsTransformf& arTransf);
}

void bhkStream::LoadBinary(NiStream& arStream, hkQsTransformf& arTransf)
{
    float x, y, z, w;
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_translation.set(x, y, z, 0.0f);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    NiStreamLoadBinary(arStream, w);
    arTransf.m_rotation.m_vec.set(x, y, z, w);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_scale.set(x, y, z, 0.0f);
}
}   // namespace ns_bhkStream_LoadBinary_NiStream_hkQsTransformf

// @f4 0x141dbac00
namespace ns_NiBinaryStreamSave_hkVector4f {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// class key unknown (no RTTI)
class hkVector4f {
public:
    uint8_t bytes[0x10];
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<hkVector4f>(NiBinaryStream& stream, hkVector4f* values, uint32_t count)
{
    uint32_t elementSize = sizeof(hkVector4f);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_hkVector4f

// @f4 0x141dbac20
namespace ns_NiStreamSaveBinary_hkVector4f {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_hkVector4f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 16);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_hkVector4f

// @f4 0x141dbac50
namespace ns_hkObjectResource_stealContents_hkRootLevelContainer {
class DispatchInterface_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t hkRootLevelContainer_staticClass();
uint64_t hkClass_getName(uint64_t);
typedef uint64_t (*HelperCallback_4e)(uint64_t, uint64_t, uint64_t);

extern uint64_t hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkObjectResource_stealContents_hkRootLevelContainer(uint64_t arg1)
{
    const uint64_t value1 = hkSingleton_hkBuiltinTypeRegistry_s_instance;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1c*>(value1)->Invoke();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = hkRootLevelContainer_staticClass();
    const uint64_t callResult3 = hkClass_getName(callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    reinterpret_cast<HelperCallback_4e>(value7)(arg1, callResult3, callResult1);
    return;
}
}   // namespace ns_hkObjectResource_stealContents_hkRootLevelContainer
