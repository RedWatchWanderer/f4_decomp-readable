// Functions of gamebryo/corelibs/nimain/NiAdditionalGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "NiRefObject.h"
#include <stdint.h>
#include <cstdint>
#include <stddef.h>
#include "NiObject.h"

// @f4 0x141bd8f90
namespace ns_NiAdditionalGeometryData_LinkObject {
void NiObject_LinkObject();

void NiAdditionalGeometryData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiAdditionalGeometryData_LinkObject

// @f4 0x141bd8fa0
namespace ns_NiAdditionalGeometryData_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiAdditionalGeometryData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiAdditionalGeometryData_RegisterStreamables

// @f4 0x141bd8fb0
namespace ns_NiAdditionalGeometryData_SaveBinary {
// src: PC_PDB_2019 0x141bd8fb0
class Writer{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual size_t Write(const void*,unsigned);size_t written;};
class NiStream{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;void*f2b8;void*f2c0;void*f2c8;void*f2d0;void*f2d8;void*f2e0;void*f2e8;void*f2f0;void*f2f8;void*f300;void*f308;void*f310;void*f318;void*f320;void*f328;void*f330;void*f338;void*f340;void*f348;void*f350;void*f358;void*f360;void*f368;void*f370;void*f378;void*f380;void*f388;void*f390;void*f398; Writer*writer;};
inline void WriteBytes(NiStream&stream,const void*data,unsigned n){Writer*writer=stream.writer;writer->written+=writer->Write(data,n);}
class NiObject{public:virtual void SaveBinary(NiStream&);void*f8;};
class NiAdditionalGeometryData:public NiObject{public:class NiAGDDataStream{public:unsigned field0,field4,field8;void SaveBinary(NiStream&);};class NiAGDDataBlock{public:unsigned field0,field4;void*data;void*field10;void SaveBinary(NiStream&,NiAGDDataStream*,unsigned,unsigned short);};unsigned m_uiRevID;unsigned short m_usVertexCount;unsigned char m_uiDataStreamCount;bool bIsBSPackedAGD;NiAGDDataStream*m_pkDataStreamEntries;NiAGDDataBlock DataBlock;virtual void SaveBinary(NiStream&);};
void NiAdditionalGeometryData::SaveBinary(NiStream&kStream){NiObject::SaveBinary(kStream);WriteBytes(kStream,&m_usVertexCount,2);unsigned count=m_uiDataStreamCount;WriteBytes(kStream,&count,4);for(unsigned i=0;i<m_uiDataStreamCount;++i)m_pkDataStreamEntries[i].SaveBinary(kStream);count=1;WriteBytes(kStream,&count,4);bool present=DataBlock.data!=0;WriteBytes(kStream,&present,1);if(present)DataBlock.SaveBinary(kStream,m_pkDataStreamEntries,m_uiDataStreamCount,m_usVertexCount);}
}   // namespace ns_NiAdditionalGeometryData_SaveBinary

// @f4 0x141bd90d0
namespace ns_NiAdditionalGeometryData_IsEqual {
// NiAdditionalGeometryData and the records it holds are not in the shared headers yet, so the
// declarations this function needs are repeated here (layout from the class in the game).

class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t m_uiRefCount;                   // 0x08
    uint32_t m_uiUnk0C;                      // 0x0c
};

// One entry of the additional-geometry stream table, 12 bytes.
struct NiAGDDataStream
{
    uint8_t m_ucUnknown00;                   // 0x00
    uint8_t m_ucUnknown01;                   // 0x01
    uint8_t m_ucUnknown02;                   // 0x02
    uint8_t m_ucUnknown03;                   // 0x03
    uint32_t m_uiUnknown04;                  // 0x04
    uint32_t m_uiUnknown08;                  // 0x08
};

// The bytes the additional geometry carries, with their size.
struct NiAGDDataBlock
{
    uint32_t m_uiSize;                       // 0x00
    void* m_pvData;                          // 0x08
};

class NiAdditionalGeometryData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);    // slot 31

    uint32_t m_uiRevID;                      // 0x10
    uint16_t m_usVertexCount;                // 0x14
    uint8_t m_uiDataStreamCount;             // 0x16
    bool bIsBSPackedAGD;                     // 0x17
    NiAGDDataStream* m_pkDataStreamEntries;  // 0x18
    NiAGDDataBlock DataBlock;                // 0x20
};

// src: PC_PDB_2019 0x141bd90d0
bool NiAdditionalGeometryData::IsEqual(NiObject* pkObject)
{
    NiAdditionalGeometryData* pOther = static_cast<NiAdditionalGeometryData*>(pkObject);

    if (NiObject::IsEqual(pkObject) &&
        m_usVertexCount == pOther->m_usVertexCount &&
        m_uiDataStreamCount == pOther->m_uiDataStreamCount)
    {
        // Every stream record is compared field by field; any difference ends the comparison.
        for (uint32_t i = 0; i < m_uiDataStreamCount; i++)
        {
            const NiAGDDataStream* pkTheirs = &pOther->m_pkDataStreamEntries[i];
            const NiAGDDataStream* pkMine = &m_pkDataStreamEntries[i];

            if (pkMine->m_ucUnknown01 != pkTheirs->m_ucUnknown01 ||
                pkMine->m_ucUnknown02 != pkTheirs->m_ucUnknown02 ||
                pkMine->m_uiUnknown04 != pkTheirs->m_uiUnknown04 ||
                pkMine->m_ucUnknown03 != pkTheirs->m_ucUnknown03 ||
                pkMine->m_uiUnknown08 != pkTheirs->m_uiUnknown08 ||
                pkMine->m_ucUnknown00 != pkTheirs->m_ucUnknown00)
                return false;
        }

        // The data block: a different size, or different bytes, ends the comparison with true.
        if (DataBlock.m_uiSize != pOther->DataBlock.m_uiSize ||
            memcmp(DataBlock.m_pvData, pOther->DataBlock.m_pvData, DataBlock.m_uiSize) != 0)
            return true;
        return false;
    }

    return false;
}
}   // namespace ns_NiAdditionalGeometryData_IsEqual

// @f4 0x141bd9280
namespace ns_NiAdditionalGeometryData_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

void NiFree(void* p) throw();

class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis() throw();
    unsigned refCount;
};

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject() throw() {}
};

class NiAdditionalGeometryData : public NiObject
{
public:
    struct NiAGDDataStream
    {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        unsigned char b3;
        unsigned int d4;
        unsigned int d8;
    };

    struct NiAGDDataBlock
    {
        unsigned int m_uiSize;
        unsigned char* m_pucData;
        bool m_bOwned;
        unsigned char m_ucA;
        unsigned char m_ucB;

        void Free()
        {
            if (m_pucData && m_bOwned)
                NiFree(m_pucData);
            m_pucData = 0;
            m_uiSize = 0;
            m_ucA = 0;
            m_ucB = 0;
            m_bOwned = false;
        }
    };

    virtual ~NiAdditionalGeometryData() throw();

    void ClearStream(unsigned int i)
    {
        if (i < m_uiDataStreamCount && m_pkDataStreamEntries)
        {
            NiAGDDataStream& s = m_pkDataStreamEntries[i];
            s.b1 = 0;
            s.b2 = 0;
            s.d4 = 0;
            s.d8 = 0;
            s.b3 = 0;
        }
    }

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;
};

// src: PC_PDB_2019 0x141bd9280
NiAdditionalGeometryData::~NiAdditionalGeometryData() throw()
{
    DataBlock.Free();
    for (unsigned int i = 0; i < m_uiDataStreamCount; i++)
        ClearStream(i);
    NiAGDDataStream* entries = m_pkDataStreamEntries;
    if (entries)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(entries, false);
    }
}
}   // namespace ns_NiAdditionalGeometryData_dtor

// @f4 0x141bd9360
namespace ns_NiAdditionalGeometryData_SetDataBlock {
void NiFree(void* memory);
void* NiMalloc_u_int64(size_t size);

struct DataBuffer {
    bool NiAdditionalGeometryData_SetDataBlock(const void* source, uint32_t length, bool copy);

    uint8_t unk00[0x20];
    uint32_t size;
    uint32_t unk24;
    void* data;
    bool owned;
    bool unk31;
    bool unk32;
};

// Points the buffer at source (copying it when asked).
bool DataBuffer::NiAdditionalGeometryData_SetDataBlock(const void* source, uint32_t length, bool copy) {
    if (size != length) {
        if (data && owned) {
            NiFree(data);
        }
        data = 0;
        size = 0;
        unk31 = false;
        unk32 = false;
        owned = false;
    }
    if (!data) {
        if (copy) {
            unk31 = false;
            void* buffer = NiMalloc_u_int64(length);
            if (source) {
                memcpy(buffer, source, length);
            }
            source = buffer;
        }
        size = length;
        data = const_cast<void*>(source);
    }
    owned = copy;
    return true;
}
}   // namespace ns_NiAdditionalGeometryData_SetDataBlock

// @f4 0x141bd9440
namespace ns_NiAdditionalGeometryData_RemoveDataBlock {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

void NiFree(void* p) throw();

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject() throw() {}
};

class NiAdditionalGeometryData : public NiObject
{
public:
    struct NiAGDDataStream
    {
        unsigned char b0;
        unsigned char b1;
        unsigned char b2;
        unsigned char b3;
        unsigned int d4;
        unsigned int d8;
    };

    struct NiAGDDataBlock
    {
        unsigned int m_uiSize;
        unsigned char* m_pucData;
        bool m_bOwned;
        unsigned char m_ucA;
        unsigned char m_ucB;

        void Free()
        {
            if (m_pucData && m_bOwned)
                NiFree(m_pucData);
            m_pucData = 0;
            m_uiSize = 0;
            m_ucA = 0;
            m_ucB = 0;
            m_bOwned = false;
        }
    };

    virtual ~NiAdditionalGeometryData() throw();
    bool RemoveDataBlock(bool bRemoveAssociatedStreams);

    void ClearStream(unsigned int i)
    {
        if (i < m_uiDataStreamCount && m_pkDataStreamEntries)
        {
            NiAGDDataStream& s = m_pkDataStreamEntries[i];
            s.b1 = 0;
            s.b2 = 0;
            s.d4 = 0;
            s.d8 = 0;
            s.b3 = 0;
        }
    }

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;
};

// src: PC_PDB_2019 0x141bd9440
bool NiAdditionalGeometryData::RemoveDataBlock(bool bRemoveAssociatedStreams)
{
    DataBlock.Free();
    if (bRemoveAssociatedStreams)
    {
        for (unsigned int i = 0; i < m_uiDataStreamCount; i++)
            ClearStream(i);
    }
    return true;
}
}   // namespace ns_NiAdditionalGeometryData_RemoveDataBlock

// @f4 0x141bd9800
namespace ns_NiAdditionalGeometryData_NiAGDDataStream_LoadBinary {
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_c0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_de {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_fb {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiAdditionalGeometryData_NiAGDDataStream_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint8_t value5 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_54*>(value7)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult2);
    const uint8_t value11 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x2) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_7a*>(value13)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult3);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_99*>(value17)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult4);
    const uint8_t value21 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x3) = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_c0*>(value23)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value23 + 0x8) = (*reinterpret_cast<const uint64_t*>(value23 + 0x8) + callResult5);
    const uint64_t value27 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_de*>(value27)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value27 + 0x8) = (*reinterpret_cast<const uint64_t*>(value27 + 0x8) + callResult6);
    const uint64_t value31 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_fb*>(value31)->Invoke(arg1, 1);
    *reinterpret_cast<uint64_t*>(value31 + 0x8) = (*reinterpret_cast<const uint64_t*>(value31 + 0x8) + callResult7);
    return callResult7;
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataStream_LoadBinary

// @f4 0x141bd9920
namespace ns_NiAdditionalGeometryData_NiAGDDataStream_SaveBinary {
struct Cls {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t unk04;
    uint32_t unk08;
};

struct Writer {
    uint8_t unk00[8];
    uint64_t unk08;
};

struct Ctx {
    uint8_t unk00[0x3a0];
    Writer* writer;
};

extern "C" void NiAdditionalGeometryData_NiAGDDataStream_SaveBinary(Cls* self, Ctx* ctx)
{
    uint32_t tmp;
    Writer* w;
    void** vtbl;
    uint64_t n;

    tmp = self->unk01;
    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    tmp = self->unk02;
    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[6])(w, &self->unk04, 4);
    w->unk08 += n;

    tmp = self->unk03;
    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    w = ctx->writer;
    tmp = 0;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->unk08 += n;

    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[6])(w, &self->unk08, 4);
    w->unk08 += n;

    w = ctx->writer;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(Writer*, void*, uint32_t)>(vtbl[6])(w, self, 1);
    w->unk08 += n;
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataStream_SaveBinary

// @f4 0x141bd9a80
namespace ns_NiAdditionalGeometryData_NiAGDDataStream_FillInByteSizeArray {
// src: PC_PDB_2019 0x141bd9a80
// src: PC_PDB_2019 0x141bd9a80

struct NiAGDDataStream {
    uint8_t m_flags;
    uint8_t m_type;

    void FillInByteSizeArray(uint32_t* sizeArray, uint32_t& index) const;
};

void NiAGDDataStream::FillInByteSizeArray(uint32_t* sizeArray, uint32_t& index) const {
    switch (m_type) {
        case 4:  sizeArray[index++] = 4;
        case 3:  sizeArray[index++] = 4;
        case 2:  sizeArray[index++] = 4;
        case 1:  sizeArray[index++] = 4; break;
        case 8:  sizeArray[index++] = 4;
        case 7:  sizeArray[index++] = 4;
        case 6:  sizeArray[index++] = 4;
        case 5:  sizeArray[index++] = 4; break;
        case 12: sizeArray[index++] = 4;
        case 11: sizeArray[index++] = 4;
        case 10: sizeArray[index++] = 4;
        case 9:  sizeArray[index++] = 4; break;
        case 16: sizeArray[index++] = 2;
        case 15: sizeArray[index++] = 2;
        case 14: sizeArray[index++] = 2;
        case 13: sizeArray[index++] = 2; break;
        case 20: sizeArray[index++] = 2;
        case 19: sizeArray[index++] = 2;
        case 18: sizeArray[index++] = 2;
        case 17: sizeArray[index++] = 2; break;
        case 24: sizeArray[index++] = 1;
        case 23: sizeArray[index++] = 1;
        case 22: sizeArray[index++] = 1;
        case 21: sizeArray[index++] = 1; break;
        case 28: sizeArray[index++] = 1;
        case 27: sizeArray[index++] = 1;
        case 26: sizeArray[index++] = 1;
        case 25: sizeArray[index++] = 1; break;
        case 32: sizeArray[index++] = 1;
        case 31: sizeArray[index++] = 1;
        case 30: sizeArray[index++] = 1;
        case 29: sizeArray[index++] = 1; break;
        default: break;
    }
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataStream_FillInByteSizeArray

// @f4 0x141bd9bd0
namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_LoadBinary {
// Loads the packed geometry block: the block size and its bytes, then the offsets of
// every block inside it, and for each block the component list the streams use and the
// bytes those components describe for every vertex. The block owns the memory it reads
// into, so it frees it when the data are replaced.


// The stream's underlying byte source. Read fills the buffer and returns how many
// bytes it took; written counts the bytes consumed so far.
class Reader {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual size_t Read(void*, size_t);
    size_t written;
};

class NiStream {
public:
    char pad0[0x398];
    Reader* reader;     // +0x398: the byte source the loader reads through
};

class NiObject {
public:
    virtual void slot0();
    void NiObject_LoadBinary(NiStream&);
    void* f8;
};

// Reads n bytes into data and accounts for them on the stream.
inline void ReadBytes(NiStream& stream, void* data, size_t n) {
    Reader* reader = stream.reader;
    reader->written += reader->Read(data, n);
}

class NiAdditionalGeometryData : public NiObject {
public:
    // A single-byte set of flags, so the flag byte has its own initialisation.
    class NiTFlagsU8 {
    public:
        unsigned char m_uFlags;
        NiTFlagsU8() : m_uFlags(0) {}
        void SetFlags(unsigned char flags) { m_uFlags = flags; }
    };

    // One geometry stream: how it is read, its size, and where it lands in the block.
    class NiAGDDataStream {
    public:
        NiTFlagsU8 m_uFlags;          // +0
        unsigned char m_uiType;       // +1
        unsigned char m_uiUnitSize;   // +2
        unsigned char m_uiStride;     // +3
        unsigned int m_uiTotalSize;   // +4
        unsigned int m_uiBlockOffset; // +8
        NiAGDDataStream() : m_uiType(0), m_uiUnitSize(0), m_uiStride(0),
                            m_uiTotalSize(0), m_uiBlockOffset(0) {
            m_uFlags.SetFlags(2);
        }
        void LoadBinary(NiStream&);
    };

    // The packed block the streams read from.
    class NiAGDDataBlock {
    public:
        unsigned int m_uiDataBlockSize;   // +0
        char pad4[4];
        unsigned char* m_pucDataBlock;    // +8
        bool m_bOwnData;                  // +0x10
        bool m_bBSHeap;
        bool m_bIsTempData;
        void LoadBinary(NiStream&, NiAGDDataStream*, unsigned int, unsigned short);
    };

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiAGDDataBlock DataBlock;

    virtual void LoadBinary(NiStream&);
};

// Allocates the block's memory.
void* NiMalloc(size_t n);

// src: PC_PDB_2019 0x141bd9bd0
void NiAdditionalGeometryData::NiAGDDataBlock::LoadBinary(NiStream& kStream,
        NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams, unsigned short usVertexCount) {
    ReadBytes(kStream, &m_uiDataBlockSize, sizeof(m_uiDataBlockSize));
    m_pucDataBlock = (unsigned char*)NiMalloc(m_uiDataBlockSize);
    m_bOwnData = true;

    // The block starts with the count of blocks and their offsets inside it.
    unsigned int uiNumBlocks;
    ReadBytes(kStream, &uiNumBlocks, sizeof(uiNumBlocks));

    unsigned int auiBlockOffsets[32];
    ReadBytes(kStream, auiBlockOffsets, uiNumBlocks * sizeof(unsigned int));

    for (unsigned int i = 0; i < uiNumBlocks; ++i) {
        unsigned int uiNumComps;
        ReadBytes(kStream, &uiNumComps, sizeof(uiNumComps));

        unsigned int auiCompArray[32];
        ReadBytes(kStream, auiCompArray, uiNumComps * sizeof(unsigned int));

        // This block's bytes start at its offset inside the packed data.
        unsigned char* pucBlockData = m_pucDataBlock + auiBlockOffsets[i];
        Reader* reader = kStream.reader;

        // The components describe one vertex each, so their total gives the stride.
        size_t uiTotalSize = 0;
        for (size_t k = 0; k < uiNumComps; ++k)
            uiTotalSize += auiCompArray[k];

        reader->written += reader->Read(pucBlockData, uiTotalSize * usVertexCount);
    }
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_LoadBinary

// @f4 0x141bd9d90
#pragma push_macro("MAX_STREAM_COMP_ARRAY_SIZE")
namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_SaveBinary {
// src: Gamebryo 2.6 CoreLibs/NiMain/NiAdditionalGeometryData.cpp + PC_PDB_2019 0x141bd9d90
// NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary (PDB 1.10.155)

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int iNumBytes);
    virtual size_t GetPosition() const;
    virtual size_t GetSize() const;
    virtual size_t ReadImpl(void* pvBuffer, size_t uiBytes);
    virtual size_t WriteImpl(const void* pvBuffer, size_t uiBytes);

    void Write(const void* pvBuffer, size_t uiBytes)
    {
        m_uiAbsoluteCurrentPos += WriteImpl(pvBuffer, uiBytes);
    }

    size_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char m_aucHeader[0x3a0];
    NiBinaryStream* m_pkOstr;
};

inline void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue)
{
    kStream.m_pkOstr->Write(&uiValue, 4);
}

inline void NiStreamSaveBinary(NiStream& kStream, const unsigned int* puiValues, unsigned int uiNumEls)
{
    kStream.m_pkOstr->Write(puiValues, uiNumEls * 4);
}

inline void NiBinaryStreamSave(NiBinaryStream& kOstr, const void* pvData, unsigned int uiNumEls,
    const unsigned int* puiComponentSizes, unsigned int uiNumComponents)
{
    size_t uiElementSize = 0;
    for (size_t ui = 0; ui < uiNumComponents; ui++)
        uiElementSize += puiComponentSizes[ui];
    kOstr.Write(pvData, uiElementSize * uiNumEls);
}

inline void NiStreamSaveBinary(NiStream& kStream, const void* pvData, unsigned int uiNumEls,
    const unsigned int* puiComponentSizes, unsigned int uiNumComponents)
{
    NiBinaryStreamSave(*kStream.m_pkOstr, pvData, uiNumEls, puiComponentSizes, uiNumComponents);
}

class NiAdditionalGeometryData
{
public:
    class NiAGDDataStream
    {
    public:
        void FillInByteSizeArray(unsigned int* puiArray, unsigned int& uiIndex, unsigned int uiMaxSize);

        unsigned char m_ucType;
        unsigned char m_ucUnitSize;
        unsigned char m_ucFlags;
        unsigned char m_ucStride;
        unsigned int m_uiBlockIndex;
        unsigned int m_uiBlockOffset;
    };

    class NiAGDDataBlock
    {
    public:
        void SaveBinary(NiStream& kStream, NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams,
            unsigned short usVertexCount);

        unsigned int m_uiDataBlockSize;
        unsigned char* m_pucDataBlock;
    };
};

#define MAX_STREAM_COMP_ARRAY_SIZE 32

// src: PC_PDB_2019 0x141bd9d90
void NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary(NiStream& kStream,
    NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams, unsigned short usVertexCount)
{
    NiStreamSaveBinary(kStream, m_uiDataBlockSize);

    unsigned int auiCompArray[MAX_STREAM_COMP_ARRAY_SIZE];
    NiAGDDataStream* apkStreamArray[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsetIndices[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsets[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int uiEndIdx = 0;

    for (unsigned int ui = 0; ui < uiNumStreams; ui++)
    {
        apkStreamArray[uiEndIdx] = &pkDataStreams[ui];
        uiEndIdx++;
    }

    for (unsigned int uj = 0; uj < uiEndIdx; uj++)
    {
        NiAGDDataStream* pkCurStream = apkStreamArray[uj];
        NiAGDDataStream* pkNextStream;
        for (unsigned int uk = 0; uk < uj; uk++)
        {
            pkNextStream = apkStreamArray[uk];
            if (pkNextStream->m_uiBlockOffset > pkCurStream->m_uiBlockOffset)
            {
                apkStreamArray[uk] = pkCurStream;
                pkCurStream = pkNextStream;
            }
        }
        apkStreamArray[uj] = pkCurStream;
    }

    unsigned int uiNumBlocks = 1;
    if (uiEndIdx != 0)
    {
        auiBlockOffsetIndices[0] = 0;
        auiBlockOffsets[0] = 0;
        NiAGDDataStream* pkLastStreamStart = apkStreamArray[0];
        for (unsigned int ul = 1; ul < uiEndIdx; ul++)
        {
            if (apkStreamArray[ul]->m_uiBlockOffset >
                pkLastStreamStart->m_ucStride * usVertexCount + pkLastStreamStart->m_uiBlockOffset)
            {
                auiBlockOffsetIndices[uiNumBlocks] = ul;
                auiBlockOffsets[uiNumBlocks] = apkStreamArray[ul]->m_uiBlockOffset;
                uiNumBlocks++;
                pkLastStreamStart = apkStreamArray[ul];
            }
        }
    }
    auiBlockOffsetIndices[uiNumBlocks] = uiEndIdx;

    NiStreamSaveBinary(kStream, uiNumBlocks);
    NiStreamSaveBinary(kStream, auiBlockOffsets, uiNumBlocks);

    if (uiNumStreams != 0)
    {
        for (unsigned int um = 0; um < uiNumBlocks; um++)
        {
            unsigned int uiCompIndex = 0;
            unsigned int uiBlockStart = auiBlockOffsetIndices[um];
            unsigned int uiBlockEnd = auiBlockOffsetIndices[um + 1];
            for (unsigned int un = uiBlockStart; un < uiBlockEnd; un++)
            {
                apkStreamArray[un]->FillInByteSizeArray(auiCompArray, uiCompIndex,
                    MAX_STREAM_COMP_ARRAY_SIZE);
            }

            unsigned int uiNumComps = uiCompIndex;
            NiStreamSaveBinary(kStream, uiNumComps);
            NiStreamSaveBinary(kStream, auiCompArray, uiNumComps);

            void* pvBlockStart = m_pucDataBlock + apkStreamArray[uiBlockStart]->m_uiBlockOffset;

            NiStreamSaveBinary(kStream, pvBlockStart, usVertexCount, auiCompArray, uiNumComps);
        }
    }
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_SaveBinary
#pragma pop_macro("MAX_STREAM_COMP_ARRAY_SIZE")

// @f4 0x141bda090
namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_IsEqual {
struct SizedData {
  uint32_t size;
  const void *data;
};

// src: reasoned name: compares byte buffers with 32-bit lengths.
bool EqualSizedData(const SizedData *left, const SizedData *right) {
  if (left->size != right->size) {
    return false;
  }
  return memcmp(left->data, right->data, left->size) == 0;
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_IsEqual

// @f4 0x141bda0e0
namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer {
extern "C" void NiFree_void(void* ptr);

struct NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer_Struct {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
};

extern "C" void NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer(NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer_Struct* self)
{
    void* ptr = self->unk08;
    if (ptr != nullptr && self->unk10 != 0) {
        NiFree_void(ptr);
    }
    self->unk08 = nullptr;
    self->unk00 = 0;
    self->unk11 = 0;
    self->unk12 = 0;
    self->unk10 = 0;
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer

// @f4 0x141bda130
namespace ns_NiBinaryStreamLoad_NiAdditionalGeometryData {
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

void NiBinaryStreamLoad_NiAdditionalGeometryData(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace ns_NiBinaryStreamLoad_NiAdditionalGeometryData

// @f4 0x141bda150
namespace ns_NiBinaryStreamSave_NiAdditionalGeometryData {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void NiBinaryStreamSave_NiAdditionalGeometryData(Stream* apThis, const void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace ns_NiBinaryStreamSave_NiAdditionalGeometryData

// @f4 0x141bda170
namespace ns_NiStreamLoadBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadBinary_NiAdditionalGeometryData(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiAdditionalGeometryData(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace ns_NiStreamLoadBinary

// @f4 0x141bda1b0
namespace ns_NiStreamSaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void NiStreamSaveBinary_NiAdditionalGeometryData(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiAdditionalGeometryData(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace ns_NiStreamSaveBinary

// @f4 0x141bda230
namespace ns_NiAdditionalGeometryData_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned short u30;
	unsigned char u32;
};
extern void* NiAdditionalGeometryData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiAdditionalGeometryData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiAdditionalGeometryData_vftable;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u32 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_NiAdditionalGeometryData_ctor

// @f4 0x141bda290
namespace ns_NiAdditionalGeometryData_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class NiAdditionalGeometryData
{
public:
    NiAdditionalGeometryData* NiAdditionalGeometryData_scalar_deleting_dtor(uint32_t deleteFlags);
};

void NiAdditionalGeometryData_dtor(NiAdditionalGeometryData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

NiAdditionalGeometryData* NiAdditionalGeometryData::NiAdditionalGeometryData_scalar_deleting_dtor(uint32_t deleteFlags)
{
    NiAdditionalGeometryData_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiAdditionalGeometryData_scalar_deleting_dtor

// @f4 0x141bda370
namespace ns_NiAdditionalGeometryData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAdditionalGeometryData_ms_RTTI;

class NiAdditionalGeometryData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAdditionalGeometryData::GetRTTI() const
{
    return &NiAdditionalGeometryData_ms_RTTI;
}
}   // namespace ns_NiAdditionalGeometryData_GetRTTI

// @f4 0x141bda380
namespace ns_NiAdditionalGeometryData_IncRevisionID {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
void NiAdditionalGeometryData_IncRevisionID(UnknownRecord* record)
{
    ++record->unk10;
}
}   // namespace ns_NiAdditionalGeometryData_IncRevisionID

// @f4 0x141bda390
namespace ns_NiBinaryStreamLoad_NiBinaryStream_void_u_int_u_int_u_int {
struct Processor
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t unk28(void* arg, uint64_t total) = 0;

    uint64_t accumulated;
};

void NiBinaryStreamLoad_NiBinaryStream_void_u_int_u_int_u_int(Processor* processor, void* arg, uint32_t factor, uint32_t* values, uint32_t count)
{
    uint64_t sum = 0;
    for (uint64_t i = 0; i < count; ++i)
        sum += values[i];

    processor->accumulated += processor->unk28(arg, sum * factor);
}
}   // namespace ns_NiBinaryStreamLoad_NiBinaryStream_void_u_int_u_int_u_int

// @f4 0x141bda430
namespace ns_NiBinaryStreamSave_NiBinaryStream_void_u_int_u_int_u_int {
struct Stream
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual uint64_t unk30(void* value, uint64_t byteCount);

    uint64_t written;
};

void NiBinaryStreamSave_NiBinaryStream_void_u_int_u_int_u_int(Stream* stream, void* value, uint32_t elementCount, const uint32_t* componentSizes, uint32_t componentCount)
{
    uint64_t totalSize = 0;
    for (uint64_t i = 0; i < componentCount; ++i)
        totalSize += componentSizes[i];

    uint64_t byteCount = totalSize * elementCount;
    stream->written += stream->unk30(value, byteCount);
}
}   // namespace ns_NiBinaryStreamSave_NiBinaryStream_void_u_int_u_int_u_int

// @f4 0x142af02f0
namespace ns_init_NiAdditionalGeometryData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAdditionalGeometryData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAdditionalGeometryData type by name.  src: STRING "NiAdditionalGeometryData"
void init_NiAdditionalGeometryData_ms_RTTI()
{
    NiRTTI_ctor(&NiAdditionalGeometryData_ms_RTTI, "NiAdditionalGeometryData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiAdditionalGeometryData_ms_RTTI
