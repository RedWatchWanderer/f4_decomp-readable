// Functions of bsmain/BSTableCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141d094b0
namespace ns_BSTableCurve_ctor_void {
extern long NiRefObject_ms_uiObjects;

struct NiRefObject
{
    virtual void unknown000();
    uint32_t unknown008;

    NiRefObject() : unknown008(0)
    {
        InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
};

struct BSTableCurve : NiRefObject
{
    void* unknown010;
    uint32_t unknown018;

    BSTableCurve() : unknown010(nullptr), unknown018(0)
    {
    }
};

BSTableCurve* BSTableCurve_ctor(BSTableCurve* object)
{
    __assume(object != nullptr);
    new (object) BSTableCurve();
    return object;
}
}   // namespace ns_BSTableCurve_ctor_void

// @f4 0x141d094f0
namespace ns_BSTableCurve_dtor {
extern uint8_t NiRefObject_vftable[];
extern uint8_t BSTableCurve_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSTableCurve_dtor(uint64_t *argument1)

{
  int64_t value1;

  value1 = argument1[2];
  *argument1 = (uint64_t)BSTableCurve_vftable;
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  *argument1 = (uint64_t)NiRefObject_vftable;
  _InterlockedDecrement((long *)(&NiRefObject_ms_uiObjects));
  return;
}
}   // namespace ns_BSTableCurve_dtor

// @f4 0x141d09600
namespace ns_BSTableCurve_LoadBinary {
class StreamReader
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint64_t size);

    uint64_t field08;
};

class Stream
{
public:
    uint64_t unk000[115];
    StreamReader* reader;   // 398
};

struct Table
{
    uint8_t field00[0x10];
    uint32_t* values;   // 10
    uint32_t count;     // 18
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void*, int*);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem
{
    uint32_t value;
    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

static inline void ReadBytes(Stream* stream, void* buffer, uint64_t size)
{
    StreamReader* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void BSTableCurve_LoadBinary(Table* self, Stream* stream)
{
    ReadBytes(stream, &self->count, 4);
    self->values = (uint32_t*)new ArrayItem[self->count];
    ReadBytes(stream, self->values, (uint64_t)self->count * 4);
}
}   // namespace ns_BSTableCurve_LoadBinary

// @f4 0x141d096d0
namespace ns_BSTableCurve_SaveBinary {
class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual unsigned __int64 Write(const void* pSrc, unsigned __int64 uiSize) = 0;

    unsigned __int64 m_pos;
};

class NiStream
{
public:
    char pad00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

template <typename T>
inline void NiStreamSaveBinary(NiStream& stream, const T* pData, unsigned int uiCount)
{
    NiBinaryStream* pWriter = stream.m_pkOstr;
    pWriter->m_pos += pWriter->Write(pData, static_cast<unsigned int>(uiCount * sizeof(T)));
}

class BSTableCurve : public NiRefObject
{
public:
    float* pfTableA;
    unsigned int uiTableSize;

    void SaveBinary(NiStream& stream);
};

// src: PC_PDB_2019 0x141d096d0
void BSTableCurve::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary<unsigned int>(stream, &uiTableSize, 1);
    NiStreamSaveBinary<float>(stream, pfTableA, uiTableSize);
}
}   // namespace ns_BSTableCurve_SaveBinary

// @f4 0x141d09750
namespace ns_BSTableCurve_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTableCurve_dtor(void*, int);

void* BSTableCurve_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTableCurve_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTableCurve_scalar_deleting_dtor
