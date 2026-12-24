// Functions of gamebryo/corelibs/nisystem/NiBinaryStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f180
namespace ns_NiBinaryStream_ctor {
extern void* NiBinaryStream_vftable[];

void** NiBinaryStream_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = NiBinaryStream_vftable;
	return apThis;
}
}   // namespace ns_NiBinaryStream_ctor

// @f4 0x141b3f1a0
namespace ns_NiBinaryStream_dtor {
// src: RTTI
class NiBinaryStream
{
public:
    NiBinaryStream() {}
    virtual ~NiBinaryStream();

    void NiBinaryStream_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiBinaryStream::NiBinaryStream_dtor()
{
    this->NiBinaryStream::NiBinaryStream();
}
}   // namespace ns_NiBinaryStream_dtor

// @f4 0x141b3f1c0
namespace ns_NiBinaryStream_GetPosition {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* NiBinaryStream_GetPosition(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_NiBinaryStream_GetPosition

// @f4 0x141b3f1d0
namespace ns_NiBinaryStream_GetBufferInfo {
// src: REASONED clears the selected fields in the output object.
void ClearOutputFieldsAt0And8And10And18And20And28(const void*, uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
}
}   // namespace ns_NiBinaryStream_GetBufferInfo

// @f4 0x141b3f1f0
namespace ns_NiBinaryStream_GetLine {
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* pvBuffer, size_t uiBytes);
    virtual size_t DoWrite(const void* pvBuffer, size_t uiBytes);

    size_t Read(void* pvBuffer, size_t uiBytes)
    {
        size_t uiRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    size_t GetLine(char* pBuffer, size_t uiMaxBytes);

    size_t m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 0x141b3f1f0
size_t NiBinaryStream::GetLine(char* pBuffer, size_t uiMaxBytes)
{
    size_t uiBytesRead = 0;
    size_t i = 0;
    while (i + 1 < uiMaxBytes) {
        char c;
        size_t uiRead = Read(&c, 1);
        uiBytesRead += uiRead;
        if (uiRead != 1 || c == '\n')
            break;
        if (c != '\r')
            pBuffer[i++] = c;
    }
    pBuffer[i] = 0;
    return uiBytesRead;
}
}   // namespace ns_NiBinaryStream_GetLine

// @f4 0x141b3f290
namespace ns_NiBinaryStream_PutS {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);

int64_t NiBinaryStream_PutS(int64_t *argument1,char *argument2)

{

  char value1;

  int64_t value2;

  int64_t value3;

  value3 = 0;

  value1 = *argument2;

  while( true ) {

    if (value1 == '\0') {

      return value3;

    }

    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(1));

    argument2 = argument2 + 1;

    argument1[1] = argument1[1] + value2;

    if (value2 != 1) break;

    value3 = value3 + 1;

    value1 = *argument2;

  }

  return value3;

}
}   // namespace ns_NiBinaryStream_PutS

// @f4 0x141b3f2f0
namespace ns_NiBinaryStream_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiBinaryStream@@)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream() {}
};

// src: RTTI (slot 0 of NiBinaryStream's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBinaryStream* object, unsigned int flags)
{
    object->NiBinaryStream::~NiBinaryStream();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiBinaryStream_scalar_deleting_dtor
