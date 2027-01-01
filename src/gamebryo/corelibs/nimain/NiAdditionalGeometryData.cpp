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
#include "shared/NiBinaryStream.h"
#include "types/NiStream.h"
#include "types/NiRTTI.h"
#include "layout/NiBinaryStream.h"

// @f4 0x141bd8f90  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:965
void NiObject_LinkObject();

void NiAdditionalGeometryData_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141bd8fa0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:970
void NiObject_RegisterStreamables();

void NiAdditionalGeometryData_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141bd8fb0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:975
namespace ns_NiAdditionalGeometryData_SaveBinary {
// src: PC_PDB_2019 0x141bd8fb0
class NiBinaryStream{public:virtual void slot0();virtual void slot1();virtual void Seek();virtual void GetPosition();virtual void GetBufferInfo();virtual void DoRead();virtual size_t Write(const void*,unsigned);size_t m_uiAbsoluteCurrentPos;};
class NiStream{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;void*f2b8;void*f2c0;void*f2c8;void*f2d0;void*f2d8;void*f2e0;void*f2e8;void*f2f0;void*f2f8;void*f300;void*f308;void*m_pkSearchPath;void*f318;void*m_kObjects_m_pBase;void*f328;void*f330;void*f338;void*m_kObjectSizes_m_pBase;void*f348;void*f350;void*f358;void*m_kTopObjects_m_pBase;void*f368;void*f370;void*f378;void*m_kFixedStrings_m_pBase;void*f388;void*f390;void*m_pkIstr; NiBinaryStream*m_pkOstr;};
inline void WriteBytes(NiStream&stream,const void*data,unsigned n){NiBinaryStream*writer=stream.m_pkOstr;writer->m_uiAbsoluteCurrentPos+=writer->Write(data,n);}
class NiObject{public:virtual void SaveBinary(NiStream&);void*f8;};
class NiAdditionalGeometryData:public NiObject{public:class NiAGDDataStream{public:unsigned field0,m_uiTotalSize,m_uiBlockOffset;void SaveBinary(NiStream&);};class NiAGDDataBlock{public:unsigned m_uiDataBlockSize,field4;void*m_pucDataBlock;void*field10;void SaveBinary(NiStream&,NiAGDDataStream*,unsigned,unsigned short);};unsigned m_uiRevID;unsigned short m_usVertexCount;unsigned char m_uiDataStreamCount;bool bIsBSPackedAGD;NiAGDDataStream*m_pkDataStreamEntries;NiAGDDataBlock DataBlock;virtual void SaveBinary(NiStream&);};
void NiAdditionalGeometryData::SaveBinary(NiStream&kStream){NiObject::SaveBinary(kStream);WriteBytes(kStream,&m_usVertexCount,2);unsigned uivalue=m_uiDataStreamCount;WriteBytes(kStream,&uivalue,4);for(unsigned ui=0;ui<m_uiDataStreamCount;++ui)m_pkDataStreamEntries[ui].SaveBinary(kStream);uivalue=1;WriteBytes(kStream,&uivalue,4);bool bValid=DataBlock.m_pucDataBlock!=0;WriteBytes(kStream,&bValid,1);if(bValid)DataBlock.SaveBinary(kStream,m_pkDataStreamEntries,m_uiDataStreamCount,m_usVertexCount);}
}   // namespace ns_NiAdditionalGeometryData_SaveBinary

// @f4 0x141bd90d0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:996
namespace ns_NiAdditionalGeometryData_IsEqual {
// NiAdditionalGeometryData and the records it holds are not in the shared headers yet, so the
// declarations this function needs are repeated here (layout from the class in the game).


// One entry of the additional-geometry stream table, 12 bytes.
struct NiAGDDataStream
{
    uint8_t m_uFlags;                   // 0x00
    uint8_t m_uiType;                   // 0x01
    uint8_t m_uiUnitSize;                   // 0x02
    uint8_t m_uiStride;                   // 0x03
    uint32_t m_uiTotalSize;                  // 0x04
    uint32_t m_uiBlockOffset;                  // 0x08
};

// The bytes the additional geometry carries, with their size.
struct NiAGDDataBlock
{
    uint32_t m_uiDataBlockSize;                       // 0x00
    void* m_pucDataBlock;                          // 0x08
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
        for (uint32_t ui = 0; ui < m_uiDataStreamCount; ui++)
        {
            const NiAGDDataStream* pkTheirs = &pOther->m_pkDataStreamEntries[ui];
            const NiAGDDataStream* pkMine = &m_pkDataStreamEntries[ui];

            if (pkMine->m_uiType != pkTheirs->m_uiType ||
                pkMine->m_uiUnitSize != pkTheirs->m_uiUnitSize ||
                pkMine->m_uiTotalSize != pkTheirs->m_uiTotalSize ||
                pkMine->m_uiStride != pkTheirs->m_uiStride ||
                pkMine->m_uiBlockOffset != pkTheirs->m_uiBlockOffset ||
                pkMine->m_uFlags != pkTheirs->m_uFlags)
                return false;
        }

        // The data block: a different size, or different bytes, ends the comparison with true.
        if (DataBlock.m_uiDataBlockSize != pOther->DataBlock.m_uiDataBlockSize ||
            memcmp(DataBlock.m_pucDataBlock, pOther->DataBlock.m_pucDataBlock, DataBlock.m_uiDataBlockSize) != 0)
            return true;
        return false;
    }

    return false;
}
}   // namespace ns_NiAdditionalGeometryData_IsEqual

// @f4 0x141bd9280  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:673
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
        unsigned char m_uFlags;
        unsigned char m_uiType;
        unsigned char m_uiUnitSize;
        unsigned char m_uiStride;
        unsigned int m_uiTotalSize;
        unsigned int m_uiBlockOffset;
    };

    struct NiAGDDataBlock
    {
        unsigned int m_uiDataBlockSize;
        unsigned char* m_pucDataBlock;
        bool m_bOwnData;
        unsigned char m_bBSHeap;
        unsigned char m_bIsTempData;

        void Free()
        {
            if (m_pucDataBlock && m_bOwnData)
                NiFree(m_pucDataBlock);
            m_pucDataBlock = 0;
            m_uiDataBlockSize = 0;
            m_bBSHeap = 0;
            m_bIsTempData = 0;
            m_bOwnData = false;
        }
    };

    virtual ~NiAdditionalGeometryData() throw();

    void ClearStream(unsigned int i)
    {
        if (i < m_uiDataStreamCount && m_pkDataStreamEntries)
        {
            NiAGDDataStream& s = m_pkDataStreamEntries[i];
            s.m_uiType = 0;
            s.m_uiUnitSize = 0;
            s.m_uiTotalSize = 0;
            s.m_uiBlockOffset = 0;
            s.m_uiStride = 0;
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

// @f4 0x141bd9360  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:682
namespace ns_NiAdditionalGeometryData_SetDataBlock {
void NiFree(void* memory);
void* NiMalloc_uint64(size_t size);

struct NiAdditionalGeometryData {
    bool NiAdditionalGeometryData_SetDataBlock(const void* source, uint32_t length, bool copy);

    uint8_t unk00[0x20];
    uint32_t DataBlock_m_uiDataBlockSize;
    uint32_t unk24;
    void* DataBlock_m_pucDataBlock;
    bool DataBlock_m_bOwnData;
    bool DataBlock_m_bBSHeap;
    bool DataBlock_m_bIsTempData;
};

// Points the buffer at source (copying it when asked).
bool NiAdditionalGeometryData::NiAdditionalGeometryData_SetDataBlock(const void* pucData, uint32_t uiTotalSize, bool bCopyData) {
    if (DataBlock_m_uiDataBlockSize != uiTotalSize) {
        if (DataBlock_m_pucDataBlock && DataBlock_m_bOwnData) {
            NiFree(DataBlock_m_pucDataBlock);
        }
        DataBlock_m_pucDataBlock = 0;
        DataBlock_m_uiDataBlockSize = 0;
        DataBlock_m_bBSHeap = false;
        DataBlock_m_bIsTempData = false;
        DataBlock_m_bOwnData = false;
    }
    if (!DataBlock_m_pucDataBlock) {
        if (bCopyData) {
            DataBlock_m_bBSHeap = false;
            void* pucCopyData = NiMalloc_uint64(uiTotalSize);
            if (pucData) {
                memcpy(pucCopyData, pucData, uiTotalSize);
            }
            pucData = pucCopyData;
        }
        DataBlock_m_uiDataBlockSize = uiTotalSize;
        DataBlock_m_pucDataBlock = const_cast<void*>(pucData);
    }
    DataBlock_m_bOwnData = bCopyData;
    return true;
}
}   // namespace ns_NiAdditionalGeometryData_SetDataBlock

// @f4 0x141bd9440  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:736
namespace ns_NiAdditionalGeometryData_RemoveDataBlock {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

void NiFree(void* p) throw();


class NiAdditionalGeometryData : public NiObject
{
public:
    struct NiAGDDataStream
    {
        unsigned char m_uFlags;
        unsigned char m_uiType;
        unsigned char m_uiUnitSize;
        unsigned char m_uiStride;
        unsigned int m_uiTotalSize;
        unsigned int m_uiBlockOffset;
    };

    struct NiAGDDataBlock
    {
        unsigned int m_uiDataBlockSize;
        unsigned char* m_pucDataBlock;
        bool m_bOwnData;
        unsigned char m_bBSHeap;
        unsigned char m_bIsTempData;

        void Free()
        {
            if (m_pucDataBlock && m_bOwnData)
                NiFree(m_pucDataBlock);
            m_pucDataBlock = 0;
            m_uiDataBlockSize = 0;
            m_bBSHeap = 0;
            m_bIsTempData = 0;
            m_bOwnData = false;
        }
    };

    virtual ~NiAdditionalGeometryData() throw();
    bool RemoveDataBlock(bool bRemoveAssociatedStreams);

    void ClearStream(unsigned int i)
    {
        if (i < m_uiDataStreamCount && m_pkDataStreamEntries)
        {
            NiAGDDataStream& s = m_pkDataStreamEntries[i];
            s.m_uiType = 0;
            s.m_uiUnitSize = 0;
            s.m_uiTotalSize = 0;
            s.m_uiBlockOffset = 0;
            s.m_uiStride = 0;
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
        for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
            ClearStream(ui);
    }
    return true;
}
}   // namespace ns_NiAdditionalGeometryData_RemoveDataBlock

// @f4 0x141bd9800  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:167
namespace ns_NiAdditionalGeometryData_NiAGDDataStream_LoadBinary {
struct NiAGDDataStream   // the members used here
{
    char pad00[0x1];
    unsigned char m_uiType;   // 0x01
    unsigned char m_uiUnitSize;   // 0x02
    unsigned char m_uiStride;   // 0x03
};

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

uint64_t NiAdditionalGeometryData_NiAGDDataStream_LoadBinary(NiAGDDataStream* self, NiStream* kStream)
{
    uint8_t uivalue;
    layout::NiBinaryStream* value1 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&uivalue), 4);
    value1->m_uiAbsoluteCurrentPos = (value1->m_uiAbsoluteCurrentPos + callResult1);
    const uint8_t value5 = uivalue;
    self->m_uiType = static_cast<uint8_t>(static_cast<uint32_t>(value5));
    layout::NiBinaryStream* value7 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_54*>(value7)->Invoke(reinterpret_cast<uintptr_t>(&uivalue), 4);
    value7->m_uiAbsoluteCurrentPos = (value7->m_uiAbsoluteCurrentPos + callResult2);
    const uint8_t value11 = uivalue;
    self->m_uiUnitSize = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    layout::NiBinaryStream* value13 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_7a*>(value13)->Invoke(reinterpret_cast<uint64_t>(self) + 0x4, 4);
    value13->m_uiAbsoluteCurrentPos = (value13->m_uiAbsoluteCurrentPos + callResult3);
    layout::NiBinaryStream* value17 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_99*>(value17)->Invoke(reinterpret_cast<uintptr_t>(&uivalue), 4);
    value17->m_uiAbsoluteCurrentPos = (value17->m_uiAbsoluteCurrentPos + callResult4);
    const uint8_t value21 = uivalue;
    self->m_uiStride = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    layout::NiBinaryStream* value23 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_c0*>(value23)->Invoke(reinterpret_cast<uintptr_t>(&uivalue), 4);
    value23->m_uiAbsoluteCurrentPos = (value23->m_uiAbsoluteCurrentPos + callResult5);
    layout::NiBinaryStream* value27 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_de*>(value27)->Invoke(reinterpret_cast<uint64_t>(self) + 0x8, 4);
    value27->m_uiAbsoluteCurrentPos = (value27->m_uiAbsoluteCurrentPos + callResult6);
    layout::NiBinaryStream* value31 = reinterpret_cast<layout::NiBinaryStream*>(kStream->m_pkIstr);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_fb*>(value31)->Invoke(reinterpret_cast<uint64_t>(self), 1);
    value31->m_uiAbsoluteCurrentPos = (value31->m_uiAbsoluteCurrentPos + callResult7);
    return callResult7;
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataStream_LoadBinary

// @f4 0x141bd9920  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:183
namespace ns_NiAdditionalGeometryData_NiAGDDataStream_SaveBinary {
struct NiAGDDataStream {
    uint8_t m_uFlags;
    uint8_t m_uiType;
    uint8_t m_uiUnitSize;
    uint8_t m_uiStride;
    uint32_t m_uiTotalSize;
    uint32_t m_uiBlockOffset;
};

struct NiBinaryStream {
    uint8_t unk00[8];
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unk00[0x3a0];
    NiBinaryStream* m_pkOstr;
};

extern "C" void NiAdditionalGeometryData_NiAGDDataStream_SaveBinary(NiAGDDataStream* self, NiStream& kStream)
{
    uint32_t tmp;
    NiBinaryStream* w;
    void** vtbl;
    uint64_t n;

    tmp = self->m_uiType;
    w = kStream.m_pkOstr;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->m_uiAbsoluteCurrentPos += n;

    tmp = self->m_uiUnitSize;
    w = kStream.m_pkOstr;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->m_uiAbsoluteCurrentPos += n;

    w = kStream.m_pkOstr;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, uint32_t*, uint32_t)>(vtbl[6])(w, &self->m_uiTotalSize, 4);
    w->m_uiAbsoluteCurrentPos += n;

    tmp = self->m_uiStride;
    w = kStream.m_pkOstr;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->m_uiAbsoluteCurrentPos += n;

    w = kStream.m_pkOstr;
    tmp = 0;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, uint32_t*, uint32_t)>(vtbl[6])(w, &tmp, 4);
    w->m_uiAbsoluteCurrentPos += n;

    w = kStream.m_pkOstr;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, uint32_t*, uint32_t)>(vtbl[6])(w, &self->m_uiBlockOffset, 4);
    w->m_uiAbsoluteCurrentPos += n;

    w = kStream.m_pkOstr;
    vtbl = *reinterpret_cast<void***>(w);
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, void*, uint32_t)>(vtbl[6])(w, self, 1);
    w->m_uiAbsoluteCurrentPos += n;
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataStream_SaveBinary

// @f4 0x141bd9a80  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:42
namespace ns_NiAdditionalGeometryData_NiAGDDataStream_FillInByteSizeArray {
// src: PC_PDB_2019 0x141bd9a80
// src: PC_PDB_2019 0x141bd9a80

struct NiAGDDataStream {
    uint8_t m_flags;
    uint8_t m_type;

    void FillInByteSizeArray(uint32_t* sizeArray, uint32_t& index) const;
};

void NiAGDDataStream::FillInByteSizeArray(uint32_t* pauiDataArray, uint32_t& uiIndex) const {
    switch (m_type) {
        case 4:  pauiDataArray[uiIndex++] = 4;
        case 3:  pauiDataArray[uiIndex++] = 4;
        case 2:  pauiDataArray[uiIndex++] = 4;
        case 1:  pauiDataArray[uiIndex++] = 4; break;
        case 8:  pauiDataArray[uiIndex++] = 4;
        case 7:  pauiDataArray[uiIndex++] = 4;
        case 6:  pauiDataArray[uiIndex++] = 4;
        case 5:  pauiDataArray[uiIndex++] = 4; break;
        case 12: pauiDataArray[uiIndex++] = 4;
        case 11: pauiDataArray[uiIndex++] = 4;
        case 10: pauiDataArray[uiIndex++] = 4;
        case 9:  pauiDataArray[uiIndex++] = 4; break;
        case 16: pauiDataArray[uiIndex++] = 2;
        case 15: pauiDataArray[uiIndex++] = 2;
        case 14: pauiDataArray[uiIndex++] = 2;
        case 13: pauiDataArray[uiIndex++] = 2; break;
        case 20: pauiDataArray[uiIndex++] = 2;
        case 19: pauiDataArray[uiIndex++] = 2;
        case 18: pauiDataArray[uiIndex++] = 2;
        case 17: pauiDataArray[uiIndex++] = 2; break;
        case 24: pauiDataArray[uiIndex++] = 1;
        case 23: pauiDataArray[uiIndex++] = 1;
        case 22: pauiDataArray[uiIndex++] = 1;
        case 21: pauiDataArray[uiIndex++] = 1; break;
        case 28: pauiDataArray[uiIndex++] = 1;
        case 27: pauiDataArray[uiIndex++] = 1;
        case 26: pauiDataArray[uiIndex++] = 1;
        case 25: pauiDataArray[uiIndex++] = 1; break;
        case 32: pauiDataArray[uiIndex++] = 1;
        case 31: pauiDataArray[uiIndex++] = 1;
        case 30: pauiDataArray[uiIndex++] = 1;
        case 29: pauiDataArray[uiIndex++] = 1; break;
        default: break;
    }
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataStream_FillInByteSizeArray

// @f4 0x141bd9bd0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:395
namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_LoadBinary {
// Loads the packed geometry block: the block size and its bytes, then the offsets of
// every block inside it, and for each block the component list the streams use and the
// bytes those components describe for every vertex. The block owns the memory it reads
// into, so it frees it when the data are replaced.


// The stream's underlying byte source. Read fills the buffer and returns how many
// bytes it took; written counts the bytes consumed so far.
class NiBinaryStream {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void*, size_t);
    size_t m_uiAbsoluteCurrentPos;
};

class NiStream {
public:
    char pad0[0x398];
    NiBinaryStream* m_pkIstr;     // +0x398: the byte source the loader reads through
};


// Reads n bytes into data and accounts for them on the stream.
inline void ReadBytes(NiStream& stream, void* data, size_t n) {
    NiBinaryStream* reader = stream.m_pkIstr;
    reader->m_uiAbsoluteCurrentPos += reader->Read(data, n);
}

class NiAdditionalGeometryData : public NiObject {
public:
    // A single-byte set of flags, so the flag byte has its own initialisation.
    class NiTFlagsU8 {
    public:
        unsigned char Flags;
        NiTFlagsU8() : Flags(0) {}
        void SetFlags(unsigned char flags) { Flags = flags; }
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

    for (unsigned int um = 0; um < uiNumBlocks; ++um) {
        unsigned int uiNumComps;
        ReadBytes(kStream, &uiNumComps, sizeof(uiNumComps));

        unsigned int auiCompArray[32];
        ReadBytes(kStream, auiCompArray, uiNumComps * sizeof(unsigned int));

        // This block's bytes start at its offset inside the packed data.
        unsigned char* pvBlockStart = m_pucDataBlock + auiBlockOffsets[um];
        NiBinaryStream* reader = kStream.m_pkIstr;

        // The components describe one vertex each, so their total gives the stride.
        size_t uiTotalSize = 0;
        for (size_t k = 0; k < uiNumComps; ++k)
            uiTotalSize += auiCompArray[k];

        reader->m_uiAbsoluteCurrentPos += reader->Read(pvBlockStart, uiTotalSize * usVertexCount);
    }
}
}   // namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_LoadBinary

// @f4 0x141bd9d90  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:438
#pragma push_macro("MAX_STREAM_COMP_ARRAY_SIZE")
namespace ns_NiAdditionalGeometryData_NiAGDDataBlock_SaveBinary {
// src: Gamebryo 2.6 CoreLibs/NiMain/NiAdditionalGeometryData.cpp + PC_PDB_2019 0x141bd9d90
// NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary (PDB 1.10.155)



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

        unsigned char m_uFlags;
        unsigned char m_uiType;
        unsigned char m_uiUnitSize;
        unsigned char m_uiStride;
        unsigned int m_uiTotalSize;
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
                pkLastStreamStart->m_uiStride * usVertexCount + pkLastStreamStart->m_uiBlockOffset)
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

// @f4 0x141bda090  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:554
struct SizedData {
  uint32_t m_uiDataBlockSize;
  const void *m_pucDataBlock;
};

// src: reasoned name: compares byte buffers with 32-bit lengths.
bool EqualSizedData(const SizedData *left, const SizedData *pkOther) {
  if (left->m_uiDataBlockSize != pkOther->m_uiDataBlockSize) {
    return false;
  }
  return memcmp(left->m_pucDataBlock, pkOther->m_pucDataBlock, left->m_uiDataBlockSize) == 0;
}

// @f4 0x141bda0e0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:602
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer_Struct {
    uint32_t m_uiDataBlockSize;
    uint32_t unk04;
    void* m_pucDataBlock;
    uint8_t m_bOwnData;
    uint8_t m_bBSHeap;
    uint8_t m_bIsTempData;
    uint8_t unk13;
};

extern "C" void NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer(NiAdditionalGeometryData_NiAGDDataBlock_FreeBuffer_Struct* self)
{
    void* ptr = self->m_pucDataBlock;
    if (ptr != nullptr && self->m_bOwnData != 0) {
        NiFree_NiMemoryDefines(ptr);
    }
    self->m_pucDataBlock = nullptr;
    self->m_uiDataBlockSize = 0;
    self->m_bBSHeap = 0;
    self->m_bIsTempData = 0;
    self->m_bOwnData = 0;
}

// @f4 0x141bda130  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 DoRead(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->DoRead(apValue, auiNumEls);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags

// @f4 0x141bda150  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual __int64 DoWrite(const void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamSave_NiTFlags(NiBinaryStream* os, const void* pValue, unsigned int uiNumEls)
{
	os->m_uiAbsoluteCurrentPos += os->DoWrite(pValue, uiNumEls);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags

// @f4 0x141bda170  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;

    void NiStreamLoadBinary(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void NiStream::NiStreamLoadBinary(void* value)
{
    NiBinaryStream* s = m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 1);
}
}   // namespace ns_NiStreamLoadBinary

// @f4 0x141bda1b0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;

    void NiStreamSaveBinary(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void NiStream::NiStreamSaveBinary(void* value)
{
    NiBinaryStream* s = m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 1);
}
}   // namespace ns_NiStreamSaveBinary

// @f4 0x141bda230  gamebryo/corelibs/nimain/NiAdditionalGeometryData.inl:136
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 m_pkDataStreamEntries;
	unsigned int DataBlock_m_uiDataBlockSize;
	char pad24[0x4];
	unsigned __int64 DataBlock_m_pucDataBlock;
	unsigned short u30;
	unsigned char DataBlock_m_bIsTempData;
};
extern void* NiAdditionalGeometryData_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiAdditionalGeometryData_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiAdditionalGeometryData_vftable;
	apThis->DataBlock_m_uiDataBlockSize = 0;
	apThis->DataBlock_m_pucDataBlock = 0;
	apThis->u30 = 0;
	apThis->DataBlock_m_bIsTempData = 0;
	apThis->u10 = 0;
	apThis->m_pkDataStreamEntries = 0;
	return apThis;
}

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

// @f4 0x141bda370  gamebryo/corelibs/nimain/NiAdditionalGeometryData.h:34
namespace ns_NiAdditionalGeometryData_GetRTTI {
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

// @f4 0x141bda380  gamebryo/corelibs/nimain/NiAdditionalGeometryData.inl:94
struct UnknownRecord
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int m_uiRevID;
};
void NiAdditionalGeometryData_IncRevisionID(UnknownRecord* record)
{
    ++record->m_uiRevID;
}

// @f4 0x141bda390  gamebryo/corelibs/nisystem/nibinaryloadsave.h:50
struct Processor
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint64_t DoRead(void* arg, uint64_t total) = 0;

    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiAdditionalGeometryData(Processor* is, void* apvValue, uint32_t auiNumEls, uint32_t* apuiComponentSizes, uint32_t auiNumComponents)
{
    uint64_t uiSize = 0;
    for (uint64_t uiComp = 0; uiComp < auiNumComponents; ++uiComp)
        uiSize += apuiComponentSizes[uiComp];

    is->m_uiAbsoluteCurrentPos += is->DoRead(apvValue, uiSize * auiNumEls);
}

// @f4 0x141bda430  gamebryo/corelibs/nisystem/nibinaryloadsave.h:106
namespace ns_NiBinaryStreamSave_NiAdditionalGeometryData {
struct NiBinaryStream
{
    virtual void unk00();
    virtual void unk08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t DoWrite(void* value, uint64_t byteCount);

    uint64_t m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamSave_NiAdditionalGeometryData(NiBinaryStream& os, void* pvValue, uint32_t uiNumEls, const uint32_t* puiComponentSizes, uint32_t uiNumComponents)
{
    uint64_t uiSize = 0;
    for (uint64_t uiComp = 0; uiComp < uiNumComponents; ++uiComp)
        uiSize += puiComponentSizes[uiComp];

    uint64_t byteCount = uiSize * uiNumEls;
    os.m_uiAbsoluteCurrentPos += os.DoWrite(pvValue, byteCount);
}
}   // namespace ns_NiBinaryStreamSave_NiAdditionalGeometryData

// @f4 0x142af02f0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:26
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
