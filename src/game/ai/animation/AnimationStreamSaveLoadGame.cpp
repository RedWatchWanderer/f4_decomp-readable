// Functions of game/ai/animation/AnimationStreamSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include <new>

// @f4 0x140f8f910
namespace ns_AnimationStreamLoadGame_dtor {
// src: RTTI
class IAnimationStreamRead
{
public:
    IAnimationStreamRead() {}
    virtual ~IAnimationStreamRead();

    void AnimationStreamLoadGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamRead::AnimationStreamLoadGame_dtor()
{
    this->IAnimationStreamRead::IAnimationStreamRead();
}
}   // namespace ns_AnimationStreamLoadGame_dtor

// @f4 0x140f8f930
namespace ns_AnimationStreamLoadGame_DoGetVersion {
// AnimationStreamLoadGame_DoGetVersion: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object {
    uint64_t unk00;  // 00
    Inner* inner;  // 08

    void AnimationStreamLoadGame_DoGetVersion();
};

void Object::AnimationStreamLoadGame_DoGetVersion()
{
    inner->Unk01();
}
}   // namespace ns_AnimationStreamLoadGame_DoGetVersion

// @f4 0x140f8f950
namespace ns_AnimationStreamLoadGame_ReadImpl_BSFixedString {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BGSLoadGameBuffer_LoadStringA_BSFixedString(void* target);

bool AnimationStreamLoadGame_ReadImpl_BSFixedString(Object* object)
{
    BGSLoadGameBuffer_LoadStringA_BSFixedString(object->unknown008);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_BSFixedString

// @f4 0x140f8f970
namespace ns_AnimationStreamLoadGame_ReadImpl_u_int64 {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_u_int64(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 8, 8);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_u_int64

// @f4 0x140f8f9a0
namespace ns_AnimationStreamLoadGame_ReadImpl_u_int {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_u_int(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_u_int

// @f4 0x140f8f9d0
namespace ns_AnimationStreamLoadGame_ReadImpl_int {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read4BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 4, 4);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_int

// @f4 0x140f8fa00
namespace ns_AnimationStreamLoadGame_ReadImpl_u_short {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool AnimationStreamLoadGame_ReadImpl_u_short(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_u_short

// @f4 0x140f8fa30
namespace ns_AnimationStreamLoadGame_ReadImpl_short {
extern void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

// src: REASONED reads the fixed-width record from the bound stream and reports success.
bool Read2BytesFromBoundStream(void* const* stream, void* destination) {
    BGSLoadGameBuffer_LoadDataEndian(stream[1], destination, 2, 2);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_short

// @f4 0x140f8fa60
namespace ns_AnimationStreamLoadGame_ReadImpl_u_char {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f8fa60 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool AnimationStreamLoadGame_ReadImpl_u_char(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f8fa60::AnimationStreamLoadGame_ReadImpl_u_char(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_u_char

// @f4 0x140f8fa90
namespace ns_AnimationStreamLoadGame_ReadImpl_bool {
// Read from the save file: buffer, element size, element count.
void BGSLoadGameBuffer_LoadDataEndian(void* loadGame, void* buffer, uint32_t size, uint32_t count);

// Stand-in for PathingStreamLoadGame.
struct PathingStreamLoadGame140f8fa90 {
    void* vftable;   // 00
    void* loadGame;  // 08

    bool AnimationStreamLoadGame_ReadImpl_bool(void* buffer);
};

// src: RTTI - PathingStreamLoadGame, virtual function slot 10: read one byte from the save.
bool PathingStreamLoadGame140f8fa90::AnimationStreamLoadGame_ReadImpl_bool(void* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(loadGame, buffer, 1, 1);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_bool

// @f4 0x140f8fac0
namespace ns_AnimationStreamLoadGame_ReadImpl_float {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint8_t AnimationStreamLoadGame_ReadImpl_float(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSLoadGameBuffer_LoadDataEndian(value1, arg2, 4, 4);
    return 1;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_float

// @f4 0x140f8faf0
namespace ns_AnimationStreamLoadGame_ReadImpl_BSResource_ID {
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* out, uint32_t size, uint32_t elemSize);
};

namespace BSResource {
    struct FileID {
        uint32_t file;
        uint32_t ext;
        FileID() {}
        FileID(uint32_t a, uint32_t b);
    };
    struct ID : public FileID {
        uint32_t dir;
        ID(uint32_t f, uint32_t e, uint32_t d) : FileID(f, e), dir(d) {}
        void SetFile(FileID fid) {
            file = fid.file;
            ext = fid.ext;
        }
    };
}

struct Loader {
    uint64_t pad00;
    BGSLoadGameBuffer* buf;
};

bool AnimationStreamLoadGame_ReadImpl_BSResource_ID(Loader* self, BSResource::ID* out) {
    uint32_t dir;
    uint32_t file;
    uint32_t ext;
    self->buf->LoadDataEndian(&dir, 4, 4);
    self->buf->LoadDataEndian(&file, 4, 4);
    self->buf->LoadDataEndian(&ext, 4, 4);
    BSResource::ID id(file, ext, dir);
    uint64_t packed = (static_cast<uint64_t>(id.ext) << 32) | id.file;
    out->dir = id.dir;
    out->file = static_cast<uint32_t>(packed);
    out->ext = static_cast<uint32_t>(packed >> 32);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_BSResource_ID

// @f4 0x140f8fb90
namespace ns_AnimationStreamLoadGame_ReadImpl_hkVector4f {
extern "C" {
    void BGSLoadGameBuffer_LoadDataEndian(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t AnimationStreamLoadGame_ReadImpl_hkVector4f(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void**)((uint8_t*)param_rcx + 8);
    uint32_t param_r8_adj = 0x10;

    BGSLoadGameBuffer_LoadDataEndian(param_rcx_8, param_rdx, param_r8_adj, 4);

    return 1;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_hkVector4f

// @f4 0x140f8fbc0
namespace ns_AnimationStreamLoadGame_ReadImpl_hkQuaternionf {
extern "C" {
    void BGSLoadGameBuffer_LoadDataEndian(void* param_rcx, void* param_rdx, uint32_t param_r8, uint32_t param_r9);
}

int8_t AnimationStreamLoadGame_ReadImpl_hkQuaternionf(void* param_rcx, void* param_rdx, void* param_r8, uint32_t param_r9)
{
    void* param_rcx_8 = *(void**)((uint8_t*)param_rcx + 8);
    uint32_t param_r8_adj = 0x10;

    BGSLoadGameBuffer_LoadDataEndian(param_rcx_8, param_rdx, param_r8_adj, 4);

    return 1;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_hkQuaternionf

// @f4 0x140f8fbf0
namespace ns_AnimationStreamLoadGame_ReadImpl_hkQsTransformf {
// AnimationStreamLoadGame, virtual function slot 3 (src: RTTI, owner tag in pack).
// Appends two 16-byte records to the stream's buffer and dispatches the payload
// at offset 0x10 to the next virtual method.
void BGSLoadGameBuffer_LoadDataEndian(void* dest, void* src, uint32_t size, uint32_t count);

class AnimationStreamLoadGame {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(void* p) = 0;

    void* mBuffer;

    bool LoadGame(void* data);
};

bool AnimationStreamLoadGame::LoadGame(void* data)
{
    BGSLoadGameBuffer_LoadDataEndian(mBuffer, data, 16, 4);
    BGSLoadGameBuffer_LoadDataEndian(mBuffer, (char*)data + 0x20, 16, 4);
    vfn4((char*)data + 0x10);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_hkQsTransformf

// @f4 0x140f8fc50
namespace ns_AnimationStreamLoadGame_ReadImpl_SubgraphIdentifier {
struct AnimationHandle {
    void* value;
};

class AnimationLoadStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void ReadHandle(void** value);
};

extern AnimationHandle* SubgraphIdentifier_ctor_u_int64(AnimationHandle* handle, void* value);

bool AnimationStreamLoadGame_ReadImpl_SubgraphIdentifier(AnimationLoadStream* stream, AnimationHandle* result)
{
    void* value;
    stream->ReadHandle(&value);

    AnimationHandle handle;
    *result = *SubgraphIdentifier_ctor_u_int64(&handle, value);
    return true;
}
}   // namespace ns_AnimationStreamLoadGame_ReadImpl_SubgraphIdentifier

// @f4 0x140f8fc90
namespace ns_AnimationStreamSaveGame_dtor {
// src: RTTI
class IAnimationStreamWrite
{
public:
    IAnimationStreamWrite() {}
    virtual ~IAnimationStreamWrite();

    void AnimationStreamSaveGame_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IAnimationStreamWrite::AnimationStreamSaveGame_dtor()
{
    this->IAnimationStreamWrite::IAnimationStreamWrite();
}
}   // namespace ns_AnimationStreamSaveGame_dtor

// @f4 0x140f8fcb0
namespace ns_AnimationStreamSaveGame_WriteImpl_char {
extern "C" {
    void BGSSaveGameBuffer_SaveString(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

uint8_t AnimationStreamSaveGame_WriteImpl_char(void* param_rcx, void* param_rdx)
{
    void* param_rdx_deref = *(void**)param_rdx;
    void* param_rcx_deref_1 = *(void**)((uint8_t*)param_rcx + 0x8);

    BGSSaveGameBuffer_SaveString(param_rcx_deref_1, param_rdx_deref, 0);

    return 1;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_char

// @f4 0x140f8fcd0
namespace ns_AnimationStreamSaveGame_WriteImpl_u_int64 {
struct AnimationSaveBuffer {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer* buffer;

    bool WriteImpl(const uint64_t& value);
};

bool AnimationStreamSaveGame::WriteImpl(const uint64_t& value)
{
    AnimationSaveBuffer* writer = buffer;
    const uint64_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_u_int64

// @f4 0x140f8fd30
namespace ns_AnimationStreamSaveGame_WriteImpl_u_int {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Container {
    uint32_t unk00;
    uint32_t unk04;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner {
    uint64_t unk00;
    Container* container;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_u_int(Owner* self, uint32_t* value)
{
    Container* c = self->container;
    uint32_t v = *value;
    uint32_t newSize = c->size + 4;
    if (newSize > c->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(c, newSize);
    }
    uint32_t offset = c->size;
    uint8_t* data = static_cast<uint8_t*>(c->data);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->size = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_u_int

// @f4 0x140f8fd80
namespace ns_AnimationStreamSaveGame_WriteImpl_int {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Container {
    uint32_t unk00;
    uint32_t unk04;
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Owner {
    uint64_t unk00;
    Container* container;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_int(Owner* self, uint32_t* value)
{
    Container* c = self->container;
    uint32_t v = *value;
    uint32_t newSize = c->size + 4;
    if (newSize > c->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(c, newSize);
    }
    uint32_t offset = c->size;
    uint8_t* data = static_cast<uint8_t*>(c->data);
    *reinterpret_cast<uint32_t*>(data + offset) = v;
    c->size = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_int

// @f4 0x140f8fdd0
namespace ns_AnimationStreamSaveGame_WriteImpl_u_short {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" bool AnimationStreamSaveGame_WriteImpl_u_short(void* self, uint16_t* value)
{
    Cls* arr = *reinterpret_cast<Cls**>(reinterpret_cast<uint8_t*>(self) + 8);
    uint16_t val = *value;
    uint32_t newSize = arr->size + 2;
    if (newSize > arr->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(arr, newSize);
    }
    uint32_t idx = arr->size;
    *reinterpret_cast<uint16_t*>(arr->data + idx) = val;
    arr->size = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_u_short

// @f4 0x140f8fe30
namespace ns_AnimationStreamSaveGame_WriteImpl_short {
struct AnimationSaveBuffer {
    char unknown[8];
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer* buffer, uint32_t newCapacity);

struct AnimationStreamSaveGame {
    char unknown[8];
    AnimationSaveBuffer* buffer;

    bool WriteImpl(const uint16_t& value);
};

bool AnimationStreamSaveGame::WriteImpl(const uint16_t& value)
{
    AnimationSaveBuffer* writer = buffer;
    const uint16_t savedValue = value;
    const uint32_t newSize = writer->size + sizeof(savedValue);
    if (newSize > writer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    }
    memcpy(writer->data + writer->size, &savedValue, sizeof(savedValue));
    writer->size = newSize;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_short

// @f4 0x140f8fe90
namespace ns_AnimationStreamSaveGame_WriteImpl_u_char {
// The growing byte buffer.  src: reasoned name
struct ByteBuffer {
    char pad00[0x08];
    uint8_t* data;       // +0x08
    uint32_t capacity;   // +0x10
    uint32_t count;      // +0x14
};

// The owner of the buffer.  src: reasoned name
struct BufferOwner {
    char pad00[0x08];
    ByteBuffer* buffer;  // +0x08
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t needed);

// Appends the byte to the owner's buffer.
bool AnimationStreamSaveGame_WriteImpl_u_char(BufferOwner* self, const uint8_t* value)
{
    ByteBuffer* buffer = self->buffer;
    uint8_t byte = *value;

    uint32_t needed = buffer->count + 1;
    if (needed > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, needed);

    buffer->data[buffer->count] = byte;
    buffer->count = needed;

    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_u_char

// @f4 0x140f8fee0
namespace ns_AnimationStreamSaveGame_WriteImpl_bool {
// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
    char* pBuffer;
};

// src: PDB 1.10.155
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

// src: PDB 1.10.155
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    bool WriteImpl(const bool* arbBool);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int newSize); // BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155

// AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
bool AnimationStreamSaveGame::WriteImpl(const bool* arbBool)
{
    BGSSaveGameBuffer* apSaveGameBuffer = this->apSaveGameBuffer;
    bool value = *arbBool;
    unsigned int iNewPosition = apSaveGameBuffer->iBufferPosition + 1;

    if (iNewPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, iNewPosition);

    apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = value;
    apSaveGameBuffer->iBufferPosition = iNewPosition;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_bool

// @f4 0x140f8ff30
namespace ns_AnimationStreamSaveGame_WriteImpl_float {
struct AnimationSaveBuffer {
    char base[8];
    char* data;
    uint32_t capacity;
    uint32_t used;
};

struct AnimationSaveStream {
    char base[8];
    AnimationSaveBuffer* buffer;
};

extern void BGSSaveGameBuffer_ExpandBuffer(AnimationSaveBuffer*, uint32_t);

bool AnimationStreamSaveGame_WriteImpl_float(AnimationSaveStream* stream, const float* sample)
{
    AnimationSaveBuffer* buffer = stream->buffer;
    const float value = *sample;
    const uint32_t next = buffer->used + sizeof(value);
    if (next > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, next);

    *reinterpret_cast<float*>(buffer->data + buffer->used) = value;
    buffer->used = next;
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_float

// @f4 0x140f8ff90
namespace ns_AnimationStreamSaveGame_WriteImpl_BSResource_ID {
namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // name guessed: file name hash
        unsigned int uiExt;    // name guessed: extension
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };
}

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
};

class AnimationStreamSaveGame : public IAnimationStreamWrite
{
private:
    virtual bool WriteImpl(const BSResource::ID& arResourceID);

    BGSSaveGameBuffer* apSaveGameBuffer;
};

// src: PC_PDB_2019 0x140f8ff90
bool AnimationStreamSaveGame::WriteImpl(const BSResource::ID& arResourceID)
{
    unsigned int uitemp = arResourceID.uiDir;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiFile;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    uitemp = arResourceID.uiExt;
    apSaveGameBuffer->SaveData(&uitemp, 1, 4);
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_BSResource_ID

// @f4 0x140f90050
namespace ns_AnimationStreamSaveGame_WriteImpl_hkVector4f {
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* buffer, const void* data, unsigned int size,
                              unsigned int count, int endianFlag);

struct AnimationStreamSaveGame {
    void* vtable;
    void* apSaveGameBuffer;
};

char AnimationStreamSaveGame_WriteImpl_hkVector4f(AnimationStreamSaveGame* self, const void* arVector)  // AnimationStreamSaveGame::WriteImpl  // src: PDB 1.10.155
{
    BGSSaveGameBuffer_SaveDataEndian(self->apSaveGameBuffer, arVector, 16, 4, 0);
    return 1;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_hkVector4f

// @f4 0x140f90080
namespace ns_AnimationStreamSaveGame_WriteImpl_hkQuaternionf {
// AnimationStreamSaveGame, virtual function slot 3 (src: RTTI). The real name of
// this slot is not published, so the address placeholder is kept.
class AnimationStreamSaveGame {
public:
    void* unk00;
    void* unk08;
};

extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* a1, void* a2, unsigned int a3, unsigned int a4, unsigned int a5);

bool AnimationStreamSaveGame_WriteImpl_hkQuaternionf(AnimationStreamSaveGame* self, void* arg)
{
    BGSSaveGameBuffer_SaveDataEndian(self->unk08, arg, 16u, 4u, 0u);
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_hkQuaternionf

// @f4 0x140f900b0
namespace ns_AnimationStreamSaveGame_WriteImpl_hkQsTransformf {
struct AnimationSaveBuffer;

struct AnimationTransform {
    float translation[4];
    float rotation[4];
    float scale[4];
};

void BGSSaveGameBuffer_SaveDataEndian(AnimationSaveBuffer* buffer, const void* data, uint32_t bytes,
    uint32_t elementSize, uint32_t writeFlags);

class AnimationStreamSaveGame {
public:
    virtual void Destroy();
    virtual void WriteValue();
    virtual bool WriteImpl(const AnimationTransform& transform);
    virtual bool WriteRotation(const float* rotation);

    AnimationSaveBuffer* buffer;
};

bool AnimationStreamSaveGame::WriteImpl(const AnimationTransform& transform)
{
    BGSSaveGameBuffer_SaveDataEndian(buffer, transform.translation, sizeof(transform.translation), sizeof(float), 0);
    BGSSaveGameBuffer_SaveDataEndian(buffer, transform.scale, sizeof(transform.scale), sizeof(float), 0);
    WriteRotation(transform.rotation);
    return true;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_hkQsTransformf

// @f4 0x140f90120
namespace ns_AnimationStreamSaveGame_WriteImpl_SubgraphIdentifier {
class DispatchInterface_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t AnimationStreamSaveGame_WriteImpl_SubgraphIdentifier(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    outputValue1 = value1;
    reinterpret_cast<DispatchInterface_14*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    return 1;
}
}   // namespace ns_AnimationStreamSaveGame_WriteImpl_SubgraphIdentifier

// @f4 0x140f90170
namespace ns_BGSSaveGameBuffer_SaveData_hkQuaternionf_u_int_u_int {
void BGSSaveGameBuffer_SaveDataEndian(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BGSSaveGameBuffer_SaveData_hkQuaternionf_u_int_u_int(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	BGSSaveGameBuffer_SaveDataEndian(auiArg0, auiArg1, auiArg2, 4, (unsigned int)auiArg3);
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_hkQuaternionf_u_int_u_int

// @f4 0x142ab38f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStreamSaveLoadGame {
extern unsigned char EmptyIdentifierSC_AnimationStreamSaveLoadGame[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStreamSaveLoadGame()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_AnimationStreamSaveLoadGame, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStreamSaveLoadGame
