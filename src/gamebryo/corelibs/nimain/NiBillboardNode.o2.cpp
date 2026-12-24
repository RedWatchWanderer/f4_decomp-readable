// Functions of gamebryo/corelibs/nimain/NiBillboardNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141bb8e20
namespace ns_NiBillboardNode_OnVisible {
struct Arg1;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0xfc];
	unsigned char u11c;
};

void NiBillboardNode_RotateToCamera(unsigned __int64, unsigned __int64);
void NiNode_OnVisible(unsigned __int64, Arg1*);

void NiBillboardNode_OnVisible(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (apArg1->u11c)
	{
	NiBillboardNode_RotateToCamera(auiArg0, apArg1->u18);
	}
	NiNode_OnVisible(auiArg0, apArg1);
}
}   // namespace ns_NiBillboardNode_OnVisible

// @f4 0x141bb8e70
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiBillboardNode {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiBillboardNode(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiBillboardNode

// @f4 0x141bb8e90
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiBillboardNode {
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

// src: RTTI (class key)
class NiBillboardNode;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiBillboardNode>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiBillboardNode>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiBillboardNode>);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiBillboardNode

// @f4 0x141bb8eb0
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiBillboardNode {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiStreamLoadBinary_NiTFlags_unsigned_short_NiBillboardNode(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiBillboardNode

// @f4 0x141bb8ee0
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiBillboardNode {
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

void NiStreamSaveBinary_NiTFlags_unsigned_short_NiBillboardNode(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiBillboardNode
