// Functions of Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclInstantiationInput.h"
#include "types/hclInstantiationUtil.h"

// @f4 0x141e18c10  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:188
namespace ns_hclInstantiationUtil_instantiateBuffers {
// hclInstantiationUtil::instantiateBuffers: walks the buffer definitions of a cloth setup and creates a runtime
// buffer for each one by its type; unknown types report an error.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class RefObject {
public:
    virtual ~RefObject();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();
    union {
        uint32_t sizeAndCount;  // +0x08
        struct {
            uint16_t refCount;  // +0x08
            uint16_t memSize;   // +0x0a
        };
    };
};

struct ResultFlag {
    char value;
    ResultFlag() {}
};

class BufferDef {
public:
    virtual ~BufferDef();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void Unk04();
    virtual ResultFlag Accept(RefObject* buffer);  // +0x28
    uint64_t unk08;
    uint64_t m_name;
    int32_t m_type;    // +0x18
    int32_t m_subType;   // +0x1c
};

struct hclClothData {
    uint8_t unk00[0x28];
    BufferDef** m_bufferDefinitions_m_data;  // +0x28
    int32_t m_bufferDefinitions_m_size;     // +0x30
};

struct hkArray_hclSimClothInstance_ptr {
    void** m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    void* operator[](int i) const { return m_data[i]; }
};

struct hclClothInstance {
    uint64_t unk00;
    uint64_t unk08;
    hclClothData* m_clothData;  // +0x10
    uint64_t unk18;
    hkArray_hclSimClothInstance_ptr m_simClothInstances;   // +0x20
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;  // +0x58
};

class hclInstantiationUtil {
public:
    virtual ~hclInstantiationUtil();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual RefObject* FindBufferA(BufferDef* def);              // +0x20
    virtual RefObject* FindBufferB(BufferDef* def);              // +0x28
    virtual void SetBufferA(int i, RefObject* buffer);           // +0x30
    virtual void SetBufferB(int i, RefObject* buffer);           // +0x38
    virtual void Begin();                                        // +0x40
    virtual void End();                                          // +0x48
    virtual void Rejected(int i);                                // +0x50
    virtual void Missing(int i);                                 // +0x58

    uint64_t unk08;
    hclClothInstance** m_input;   // +0x10
    int32_t* m_output;    // +0x18
public:
    void instantiateBuffers();
};

RefObject* hclSimClothInstance_createCurrentPositionsPlug(void* src);
RefObject* hclSimClothInstance_createPreviousPositionsPlug(void* src);
void hclInstantiationUtil_addCurrentPositionsBuffer(hclInstantiationUtil* self, int i, RefObject* buffer);
void hclInstantiationUtil_addScratchBuffer(hclInstantiationUtil* self, int i, RefObject* buffer);
void hclInstantiationUtil_addShadowBuffer(hclInstantiationUtil* self, int i, RefObject* buffer);
RefObject* hclScratchBuffer_ctor(void* mem, BufferDef* def);
RefObject* hclShadowBuffer_ctor(void* mem, BufferDef* def);
RefObject* hclStaticShadowBuffer_ctor(void* mem, BufferDef* def);
void hkReferencedObject_removeReference(RefObject* obj);
void hkErrStream_ctor(void* stream, char* buf, int size);
void hkOstream_operator_shl_char_2(void* stream, const char* text);
int hkError_messageWarning(int id, const char* msg, const char* file, int line);
void hkErrStream_dtor(void* stream);

static inline void RemoveRef(RefObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->sizeAndCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->sizeAndCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThis();
    }
}

static inline void* AllocBlock(int size)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return tm->allocator->BlockAlloc(size);
}

void hclInstantiationUtil::instantiateBuffers()
{
    Begin();
    hclClothInstance* data = *m_input;
    hclClothData* setup = data->m_clothData;
    *m_output = 0;
    for (int i = 0; i < setup->m_bufferDefinitions_m_size; ++i) {
        BufferDef* def = setup->m_bufferDefinitions_m_data[i];
        RefObject* buffer;
        switch (def->m_type) {
        case 1:
            buffer = hclSimClothInstance_createCurrentPositionsPlug(data->m_simClothInstances[def->m_subType]);
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addCurrentPositionsBuffer(this, i, buffer);
            } else {
                Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 2:
            buffer = hclSimClothInstance_createPreviousPositionsPlug(data->m_simClothInstances[def->m_subType]);
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addCurrentPositionsBuffer(this, i, buffer);
            } else {
                Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 4:
            buffer = FindBufferA(def);
            if (!buffer) {
                Missing(i);
            } else if (def->Accept(buffer).value) {
                SetBufferA(i, buffer);
            } else {
                Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        case 5:
            buffer = FindBufferB(def);
            if (!buffer) {
                Missing(i);
            } else if (def->Accept(buffer).value) {
                SetBufferB(i, buffer);
            } else {
                Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        case 6: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? hclScratchBuffer_ctor(mem, def) : 0;
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addScratchBuffer(this, i, buffer);
            } else {
                Rejected(i);
                RemoveRef(buffer);
            }
            break;
        }
        case 7: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? hclShadowBuffer_ctor(mem, def) : 0;
            if (!buffer) {
                Missing(i);
            } else if (def->Accept(buffer).value) {
                hclInstantiationUtil_addShadowBuffer(this, i, buffer);
            } else {
                Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        }
        case 8: {
            void* mem = AllocBlock(0x110);
            buffer = mem ? hclStaticShadowBuffer_ctor(mem, def) : 0;
            if (!buffer) {
                Missing(i);
            } else if (def->Accept(buffer).value) {
                hclInstantiationUtil_addShadowBuffer(this, i, buffer);
            } else {
                Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        }
        default: {
            char assertBuf[0x200];
            uint64_t ostr[3];
            hkErrStream_ctor(ostr, assertBuf, 0x200);
            hkOstream_operator_shl_char_2(ostr, "Unknown buffer type. Can't instantiate cloth.");
            hkError_messageWarning(0xabba38ad, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 0x156);
            hkErrStream_dtor(ostr);
            *m_output = 1;
            break;
        }
        }
    }
    End();
}
}   // namespace ns_hclInstantiationUtil_instantiateBuffers

// @f4 0x141e19050  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:129
namespace ns_hclInstantiationUtil_addDisplayBuffer {
// hclInstantiationUtil_addDisplayBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


struct hclClothInstance
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationUtil
{
    void hclInstantiationUtil_addDisplayBuffer(unsigned int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    hclInstantiationInput* m_input;
};

void hclInstantiationUtil::hclInstantiationUtil_addDisplayBuffer(unsigned int bufferIndex, hkReferencedObject* displayBuffer)
{
    m_input->m_clothInstance->hclClothInstance_setBuffer(bufferIndex, displayBuffer);
    displayBuffer->removeReference();
}
}   // namespace ns_hclInstantiationUtil_addDisplayBuffer

// @f4 0x141e190b0  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:136
namespace ns_hclInstantiationUtil_addStaticBuffer {
// hclInstantiationUtil_addStaticBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


struct hclClothInstance
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationUtil
{
    void hclInstantiationUtil_addStaticBuffer(unsigned int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    hclInstantiationInput* m_input;
};

void hclInstantiationUtil::hclInstantiationUtil_addStaticBuffer(unsigned int bufferIndex, hkReferencedObject* staticBuffer)
{
    m_input->m_clothInstance->hclClothInstance_setBuffer(bufferIndex, staticBuffer);
    staticBuffer->removeReference();
}
}   // namespace ns_hclInstantiationUtil_addStaticBuffer

// @f4 0x141e19110  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:78
namespace ns_hclInstantiationUtil_handleBufferVerificationError {
struct hkBaseObject
{
    void* vtable;
};

struct hkReferencedObject : hkBaseObject
{
    unsigned int m_memSizeAndRefCount;
};

struct hkStringPtr
{
    const char* m_stringAndFlag;
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1,
};

struct hkResult
{
    hkResultEnum m_enum;
};

struct hclBufferDefinition;
struct hclSimClothData;




struct hclClothData : hkReferencedObject
{
    hkStringPtr m_name;
    hkArray<const hclSimClothData*, hkContainerHeapAllocator> m_simClothDatas;
    hkArray<const hclBufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
};

struct hclClothInstance : hkReferencedObject
{
    const hclClothData* m_clothData;
};

struct hclBufferDefinition : hkReferencedObject
{
    hkStringPtr m_name;
    int m_type;
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationOutput
{
    hkResult m_result;
};

struct hkStreamWriter;

struct hkRefPtr
{
    void* m_pntr;
};

struct hkOstream : hkReferencedObject
{
    hkRefPtr m_writer;
};

struct hkErrStream : hkOstream
{
};

struct hclInstantiationUtil : hkReferencedObject
{
    hclInstantiationInput* m_input;
    hclInstantiationOutput* m_output;

    void handleBufferVerificationError(unsigned int bufferIndex); // hclInstantiationUtil::handleBufferVerificationError(uint)  // src: PDB 1.10.155
};


int hkError_messageWarning(int id, const char* description, const char* file, int line); // hkError::messageWarning  // src: PDB 1.10.155
void hkErrStream_ctor(hkErrStream* stream, void* buffer, int bufferSize);          // hkErrStream::hkErrStream  // src: PDB 1.10.155
void hkErrStream_dtor(hkErrStream* stream);                                        // hkErrStream::~hkErrStream  // src: PDB 1.10.155
hkOstream* hkOstream_operator_shl_char_2(hkOstream* stream, const char* text);                  // hkOstream::operator<<  // src: PDB 1.10.155
hkOstream* hkOstream_operator_shl_hkStringPtr(hkOstream* stream, const hkStringPtr& text);           // hkOstream::operator<<  // src: PDB 1.10.155

void hclInstantiationUtil::handleBufferVerificationError(unsigned int bufferIndex)
{
    const hclBufferDefinition* definition = m_input->m_clothInstance->m_clothData->m_bufferDefinitions[bufferIndex];

    switch (definition->m_type)
    {
    case 1:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Particle buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA46FA, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 87);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 2:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Particle buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA46FB, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 92);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 4:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Display buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA46FC, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 97);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 5:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Static buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA46FD, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 102);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 6:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Scratch buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA46FE, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 107);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 7:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Shadow buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA46FF, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 112);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 8:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_operator_shl_char_2(&ostr, "Static shadow buffer definition \"");
        stream = hkOstream_operator_shl_hkStringPtr(stream, definition->m_name);
        hkOstream_operator_shl_char_2(stream, "\" does not match generated buffer");
        hkError_messageWarning(0xABBA4600, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 117);
        hkErrStream_dtor(&ostr);
        break;
    }
    default:
        break;
    }

    m_output->m_result.m_enum = HK_FAILURE;
}
}   // namespace ns_hclInstantiationUtil_handleBufferVerificationError

// @f4 0x141e19400  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:27
namespace ns_hclInstantiationUtil_handleBufferInstantiationError {
// hclInstantiationUtil_handleBufferInstantiationError: hclInstantiationUtil::handleBufferInstantiationError  // src: PDB 1.10.155

extern "C" {
void hkErrStream_ctor(void* stream, void* buffer, unsigned int capacity);
void* hkOstream_operator_shl_char_2(void* stream, const char* text);
void* hkOstream_operator_shl_hkStringPtr(void* stream, const wchar_t** value);
void hkError_messageWarning(unsigned int code, const char* message, const char* file, int line);
void hkErrStream_dtor(void* stream);
}


struct BufferInfo
{
    char pad0[0x10];
    const wchar_t* name;  // +0x10
    int type;             // +0x18
};

class hclClothInstance;

struct InputMiddle
{
    char pad0[0x10];
    void* next;  // +0x10
};

struct InputTail
{
    char pad0[0x28];
    BufferInfo** buffers;  // +0x28
};

struct hclInstantiationUtil
{
    char pad0[0x10];
    hclInstantiationInput* m_input;   // +0x10
    int* m_output;        // +0x18
};

void hclInstantiationUtil_handleBufferInstantiationError(hclInstantiationUtil* self, int bufferIndex)
{
    hclInstantiationInput* head = self->m_input;
    InputMiddle* middle = (InputMiddle*)head->m_clothInstance;
    InputTail* tail = (InputTail*)middle->next;
    BufferInfo* info = tail->buffers[bufferIndex];

    char ostr[0x20];
    char assertBuf[0x200];

    switch (info->type)
    {
    case 1:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Particle buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba16fa, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 36);
        hkErrStream_dtor(ostr);
        break;
    case 2:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Particle buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba16fb, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 41);
        hkErrStream_dtor(ostr);
        break;
    case 4:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Display buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba16fc, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 46);
        hkErrStream_dtor(ostr);
        break;
    case 5:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Static buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba16fd, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 51);
        hkErrStream_dtor(ostr);
        break;
    case 6:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Scratch buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba16fe, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 56);
        hkErrStream_dtor(ostr);
        break;
    case 7:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Shadow buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba16ff, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 61);
        hkErrStream_dtor(ostr);
        break;
    case 8:
        hkErrStream_ctor(ostr, assertBuf, 0x200);
        {
            void* out = hkOstream_operator_shl_char_2(ostr, "Static shadow buffer \"");
            out = hkOstream_operator_shl_hkStringPtr(out, &info->name);
            hkOstream_operator_shl_char_2(out, "\" failed to instantiate");
        }
        hkError_messageWarning(0xabba1600, assertBuf, "Utilities\\Instantiation\\hclInstantiationUtil.cpp", 66);
        hkErrStream_dtor(ostr);
        break;
    default:
        break;
    }

    *self->m_output = 1;
}
}   // namespace ns_hclInstantiationUtil_handleBufferInstantiationError

// @f4 0x141e196f0  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:143
namespace ns_hclInstantiationUtil_addScratchBuffer {
// Object with a 16-bit reference count packed with a 16-bit owner count; slot 3 destroys it.
class hclBuffer
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void deleteThisReferencedObject();

    union
    {
        long counts;  // 0x08
        struct
        {
            uint16_t refCount;    // 0x08
            uint16_t ownerCount;  // 0x0a
        };
    };
};

class hclClothInstance;
struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationUtil
{
    uint8_t pad00[0x10];
    hclInstantiationInput* m_input;  // 0x10

    void hclInstantiationUtil_addScratchBuffer(void* unused, hclBuffer* object);
};

void hclClothInstance_setBuffer(void* data);

// Notifies the context, then drops one reference from an owned object, destroying it on the last one.
void hclInstantiationUtil::hclInstantiationUtil_addScratchBuffer(void* bufferIndex, hclBuffer* scratchBuffer)
{
    hclClothInstance_setBuffer(m_input->m_clothInstance);
    if (scratchBuffer->ownerCount != 0)
    {
        long oldCounts;
        long newCounts;
        do
        {
            oldCounts = scratchBuffer->counts;
            newCounts = (oldCounts & 0xffff0000) | ((oldCounts - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&scratchBuffer->counts, newCounts, oldCounts) != oldCounts);
        if ((uint16_t)newCounts == 0)
        {
            scratchBuffer->deleteThisReferencedObject();
        }
    }
}
}   // namespace ns_hclInstantiationUtil_addScratchBuffer

// @f4 0x141e19750  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:150
namespace ns_hclInstantiationUtil_addCurrentPositionsBuffer {
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
extern const __m128 g_vectorfConstants_32_m128_f32_0;




class hclBuffer : public hkReferencedObject
{
public:
    char pad[0x70];
    hkMatrix4f m_worldFromMesh;   // 0x80
    hkMatrix4f m_meshFromWorld;   // 0xc0
    uint32_t m_currentShadowIndex;
};

struct hclClothInstance
{
    void setBuffer(unsigned int bufferIndex, hclBuffer* buffer);
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationOutput;

class hclInstantiationUtil : public hkReferencedObject
{
protected:
    void addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer);

    hclInstantiationInput* m_input;
    hclInstantiationOutput* m_output;
};

// src: PC_PDB_2019 0x141e19750
void hclInstantiationUtil::addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer)
{
    hclClothInstance* instance = m_input->m_clothInstance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    instance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}
}   // namespace ns_hclInstantiationUtil_addCurrentPositionsBuffer

// @f4 0x141e19830  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:162
// hclInstantiationUtil::addPreviousPositionsBuffer
// src: PC_PDB_2019 0x141e19830 (Havok/Cloth/Cloth/Utilities/Instantiation/hclInstantiationUtil.cpp)


// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0001])
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;



class hclBuffer : public hkReferencedObject
{
public:
    char m_vectorBuffers[0x70];   // 10 m_positions, m_triangles, m_normals, m_tangents, m_biTangents (not used here)
    hkMatrix4f m_worldFromMesh;   // 80
    hkMatrix4f m_meshFromWorld;   // c0
};

class hclClothInstance
{
public:
    void setBuffer(unsigned int bufferIndex, hclBuffer* buffer);
};


class hclInstantiationOutput;


void hclInstantiationUtil::addPreviousPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer)
{
    hclClothInstance* clothInstance = m_input->m_clothInstance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    clothInstance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}

// @f4 0x141e19910  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:174
namespace ns_hclInstantiationUtil_addShadowBuffer {
// hclInstantiationUtil_addShadowBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


struct hclClothInstance
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationUtil
{
    void hclInstantiationUtil_addShadowBuffer(unsigned int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    hclInstantiationInput* m_input;
};

void hclInstantiationUtil::hclInstantiationUtil_addShadowBuffer(unsigned int bufferIndex, hkReferencedObject* shadowBuffer)
{
    m_input->m_clothInstance->hclClothInstance_setBuffer(bufferIndex, shadowBuffer);
    shadowBuffer->removeReference();
}
}   // namespace ns_hclInstantiationUtil_addShadowBuffer

// @f4 0x141e19970  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.cpp:181
namespace ns_hclInstantiationUtil_addStaticShadowBuffer {
// hclInstantiationUtil_addStaticShadowBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


struct hclClothInstance
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationUtil
{
    void hclInstantiationUtil_addStaticShadowBuffer(unsigned int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    hclInstantiationInput* m_input;
};

void hclInstantiationUtil::hclInstantiationUtil_addStaticShadowBuffer(unsigned int bufferIndex, hkReferencedObject* staticShadowBuffer)
{
    m_input->m_clothInstance->hclClothInstance_setBuffer(bufferIndex, staticShadowBuffer);
    staticShadowBuffer->removeReference();
}
}   // namespace ns_hclInstantiationUtil_addStaticShadowBuffer

// @f4 0x141e199c0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer.h:22
namespace ns_hclScratchBuffer_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclScratchBuffer_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclScratchBuffer_operator_new

// @f4 0x141e199f0  Havok/cloth/cloth/buffer/shadow/hclShadowBuffer.h:22
namespace ns_hclShadowBuffer_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclShadowBuffer_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclShadowBuffer_operator_new

// @f4 0x141e19a20  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBuffer.h:22
namespace ns_hclStaticShadowBuffer_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclStaticShadowBuffer_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclStaticShadowBuffer_operator_new
