// Functions of gamebryo/corelibs/nimain/NiSkinPartition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/NiBinaryStream.h"
#include "NiPointer.h"
#include "types/NiRTTI.h"

// @f4 0x141bca800  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2526
void NiObject_LinkObject();

void NiSkinPartition_LinkObject(void)
{
    NiObject_LinkObject();
}

// @f4 0x141bca810  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2531
void NiObject_RegisterStreamables();

void NiSkinPartition_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
}

// @f4 0x141bca820  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2536
namespace ns_NiSkinPartition_SaveBinary {
// src: PC_PDB_2019 0x141bca820

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { m_uiAbsoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { m_uiAbsoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
namespace BSGraphics
{
    class TriShape;
    class TriShapeDataAccess
    {
    public:
        unsigned char state[40];
        const unsigned char* pData;
    };

    class Renderer
    {
    public:
        // BSGraphics::Renderer::GetDynamicTriShapeStaticDataAccess, PC_PDB_2019.
        TriShapeDataAccess* GetTriShapeDataAccess(TriShape* shape, bool readOnly);
        void ReleaseTriShapeDataAccess(TriShapeDataAccess* access);
    };
}
extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        BSGraphics::TriShape* pRendererData;
        unsigned __int64 uiVertexDesc;
        unsigned char remaining[72];
        void SaveBinary(NiStream& stream, unsigned int vertexCount);
    };
    virtual void SaveBinary(NiStream& kStream);
    unsigned int m_uiPartitions;
    Partition* m_pkPartitions;
    void* pPositions;
    unsigned int uiVertexCount;
};
static_assert(sizeof(NiSkinPartition::Partition) == 88, "partition layout");
static_assert(sizeof(NiSkinPartition) == 48, "packet layout");

void NiSkinPartition::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    kStream.m_pkOstr->Write(m_uiPartitions);
    if (m_pkPartitions)
    {
        unsigned int uistride = static_cast<unsigned int>((m_pkPartitions->uiVertexDesc << 2) & 0x3c);
        unsigned int uivertexdatasize = uistride * uiVertexCount;
        kStream.m_pkOstr->Write(uivertexdatasize);
        kStream.m_pkOstr->Write(uistride);
        kStream.m_pkOstr->Write(m_pkPartitions->uiVertexDesc);
        BSGraphics::TriShapeDataAccess* ptda = BSGraphics_gRenderer.GetTriShapeDataAccess(m_pkPartitions->pRendererData, true);
        kStream.m_pkOstr->WriteArray(ptda->pData, uivertexdatasize);
        BSGraphics_gRenderer.ReleaseTriShapeDataAccess(ptda);
        for (unsigned int i = 0; i < m_uiPartitions; ++i)
            m_pkPartitions[i].SaveBinary(kStream, uiVertexCount);
    }
}
}   // namespace ns_NiSkinPartition_SaveBinary

// @f4 0x141bca970  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2568
namespace ns_NiSkinPartition_IsEqual {
// NiSkinPartition equality: the base NiObject comparison, the partition count, then every
// partition's scalars, bones, vertex map, weights, triangles or strips, and bone palette.


class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                // 0x00
        unsigned __int64 uiVertexDesc;      // 0x08
        void* spSegmentData;                 // 0x10
        unsigned short* m_pusBones;         // 0x18
        float* m_pfWeights;                 // 0x20
        unsigned short* m_pusVertexMap;     // 0x28
        unsigned char* m_pucBonePalette;    // 0x30
        unsigned short* m_pusTriList;       // 0x38
        unsigned short* m_pusStripLengths;  // 0x40
        unsigned short m_usVertices;        // 0x48
        unsigned short m_usTriangles;       // 0x4a
        unsigned short m_usBones;           // 0x4c
        unsigned short m_usStrips;          // 0x4e
        unsigned short m_usBonesPerVertex;  // 0x50
        unsigned char m_ucLODLevel;         // 0x52
        bool m_bGlobalVB;                   // 0x53
    };

    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiPartitions;            // 0x10
    Partition* m_pkPartitions;              // 0x18
    void* pPositions;                       // 0x20
    unsigned int uiVertexCount;             // 0x28
};

// src: PC_PDB_2019 0x141bca970
bool NiSkinPartition::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiSkinPartition* pkPart = (NiSkinPartition*)pkObject;
    unsigned int uiPartitions = m_uiPartitions;
    if (uiPartitions != pkPart->m_uiPartitions)
        return false;

    unsigned int i = 0;
    if (uiPartitions != 0)
    {
        Partition* pkThis = m_pkPartitions;
        Partition* pkOther = pkPart->m_pkPartitions;
        while (i < uiPartitions)
        {
            if (pkThis->m_usVertices != pkOther->m_usVertices)
                return false;
            if (pkThis->m_usTriangles != pkOther->m_usTriangles)
                return false;
            if (pkThis->m_usBones != pkOther->m_usBones)
                return false;
            if (pkThis->m_usStrips != pkOther->m_usStrips)
                return false;
            if (pkThis->m_usBonesPerVertex != pkOther->m_usBonesPerVertex)
                return false;

            if (memcmp(pkThis->m_pusBones, pkOther->m_pusBones,
                pkThis->m_usBones * sizeof(unsigned short)) != 0)
                return false;
            if (memcmp(pkThis->m_pusVertexMap, pkOther->m_pusVertexMap,
                pkThis->m_usVertices * sizeof(unsigned short)) != 0)
                return false;

            unsigned int uiBoneCount = pkThis->m_usBonesPerVertex * pkThis->m_usVertices;
            if (memcmp(pkThis->m_pfWeights, pkOther->m_pfWeights,
                uiBoneCount * sizeof(float)) != 0)
                return false;

            if (pkThis->m_usStrips == 0)
            {
                if (memcmp(pkThis->m_pusTriList, pkOther->m_pusTriList,
                    pkThis->m_usTriangles * (3 * sizeof(unsigned short))) != 0)
                    return false;
            }
            else
            {
                if (memcmp(pkThis->m_pusStripLengths, pkOther->m_pusStripLengths,
                    pkThis->m_usStrips * sizeof(unsigned short)) != 0)
                    return false;
                if (memcmp(pkThis->m_pusTriList, pkOther->m_pusTriList,
                    pkThis->GetStripLengthSum() * sizeof(unsigned short)) != 0)
                    return false;
            }

            if ((NULL == pkThis->m_pucBonePalette) != (NULL == pkOther->m_pucBonePalette))
                return false;
            if (pkThis->m_pucBonePalette != NULL &&
                memcmp(pkThis->m_pucBonePalette, pkOther->m_pucBonePalette, uiBoneCount) != 0)
                return false;

            i++;
            pkOther++;
            pkThis++;
        }
    }

    return true;
}
}   // namespace ns_NiSkinPartition_IsEqual

// @f4 0x141bcac50  gamebryo/corelibs/nimain/NiSkinPartition.cpp:458
namespace ns_NiSkinPartition_Partition_dtor {
struct Partition;
struct BSGeometrySegmentData;
struct IRendererResourceManager;

struct Partition
{
    void* pRendererData; // +0x0
    uint8_t pad8[0x8];
    BSGeometrySegmentData* spSegmentData; // +0x10
    void* m_pusBones; // +0x18
    void* m_pfWeights; // +0x20
    void* m_pusVertexMap; // +0x28
    void* m_pucBonePalette; // +0x30
    void* m_pusTriList; // +0x38
    void* m_pusStripLengths; // +0x40
};

struct BSGeometrySegmentData
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct IRendererResourceManager
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape(void*);
};


extern IRendererResourceManager* IRendererResourceManager_pInstance;
void NiFree_NiMemoryDefines(void*);

void NiSkinPartition_Partition_dtor(Partition* apArg1)
{
    if (apArg1->spSegmentData != 0)
    {
        BSGeometrySegmentData* value = apArg1->spSegmentData;
        apArg1->spSegmentData = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    NiFree_NiMemoryDefines(apArg1->m_pusBones);
    NiFree_NiMemoryDefines(apArg1->m_pfWeights);
    NiFree_NiMemoryDefines(apArg1->m_pusVertexMap);
    NiFree_NiMemoryDefines(apArg1->m_pucBonePalette);
    NiFree_NiMemoryDefines(apArg1->m_pusTriList);
    NiFree_NiMemoryDefines(apArg1->m_pusStripLengths);
    if (apArg1->pRendererData != 0)
    {
        IRendererResourceManager_pInstance->DecRefTriShape(apArg1->pRendererData);
        apArg1->pRendererData = 0;
    }
    if (apArg1->spSegmentData != 0)
    {
        BSGeometrySegmentData* oldSegmentData = apArg1->spSegmentData;
        if (_InterlockedDecrement((long*)&apArg1->spSegmentData->m_uiRefCount) == 0)
        {
            oldSegmentData->DeleteThis();
        }
    }
}
}   // namespace ns_NiSkinPartition_Partition_dtor

// @f4 0x141bcb3f0  gamebryo/corelibs/nimain/NiSkinPartition.cpp:932
namespace ns_NiSkinPartition_Partition_SaveBinary {
struct NiBinaryStream {
    struct Methods {
        void* unknown[6];
        size_t (*write)(NiBinaryStream*, const void*, size_t);
    };
    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    void WriteBytes(const void* data, uint32_t bytes) {
        m_uiAbsoluteCurrentPos += methods->write(this, data, bytes);
    }
    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(T));
    }
    template<class T>
    void WriteArray(const T* data, uint32_t count) {
        WriteBytes(data, count * static_cast<uint32_t>(sizeof(T)));
    }
};

struct NiStream {
    uint8_t unknown00[0x3a0];
    NiBinaryStream* m_pkOstr;
};
struct PartitionObject {
    struct Methods {
        void* unknown[30];
        void (*SaveBinary)(PartitionObject*, NiStream&);
    };
    const Methods* methods;
};
struct Renderer;
struct IndexBuffer;
struct BSGraphics_TriShapeDataAccess {
    void* pQuery;
    uint8_t unknown08[0x18];
    uint32_t uiVBSize;
    const uint8_t* pData;
    const uint8_t* pIndices;
    const uint16_t* Data() const {
        return reinterpret_cast<const uint16_t*>(pQuery ? pData + uiVBSize : pIndices);
    }
};
extern Renderer BSGraphics_gRenderer;
BSGraphics_TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(Renderer*, IndexBuffer*, bool readOnly);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(Renderer*, BSGraphics_TriShapeDataAccess*);

struct NiSkinPartition {
    struct Partition {
        IndexBuffer* pRendererData;
        uint64_t uiVertexDesc;
        PartitionObject* spSegmentData;
        uint16_t* m_pusBones;
        float* m_pfWeights;
        uint16_t* m_pusVertexMap;
        uint8_t* m_pucBonePalette;
        uint16_t* m_pusTriList;
        uint16_t* m_pusStripLengths;
        uint16_t m_usVertices, m_usTriangles, m_usBones, m_usStrips, m_usBonesPerVertex;
        uint8_t m_ucLODLevel, m_bGlobalVB;

        void SaveBinary(NiStream& kStream, uint32_t) const;
    };
};
static_assert(sizeof(NiSkinPartition::Partition) == 0x58, "partition stride");
uint32_t NiSkinPartition_Partition_GetStripLengthSum(const NiSkinPartition::Partition* partition);

// src: NiSkinPartition RTTI and its save routine, which visits each 0x58-byte partition.
void NiSkinPartition::Partition::SaveBinary(NiStream& kStream, uint32_t) const
{
    kStream.m_pkOstr->Write(m_usVertices);
    kStream.m_pkOstr->Write(m_usTriangles);
    kStream.m_pkOstr->Write(m_usBones);
    kStream.m_pkOstr->Write(m_usStrips);
    kStream.m_pkOstr->Write(m_usBonesPerVertex);
    kStream.m_pkOstr->WriteArray(m_pusBones, m_usBones);

    unsigned char bHasMap = m_pusVertexMap != 0;
    kStream.m_pkOstr->Write(bHasMap);
    if (bHasMap)
        kStream.m_pkOstr->WriteArray(m_pusVertexMap, m_usVertices);

    const uint32_t uiInteractions = static_cast<uint32_t>(m_usVertices) * m_usBonesPerVertex;
    unsigned char bHasWeights = m_pfWeights != 0;
    kStream.m_pkOstr->Write(bHasWeights);
    if (bHasWeights)
        kStream.m_pkOstr->WriteArray(m_pfWeights, uiInteractions);

    uint32_t uiListLen;
    if (m_usStrips == 0) {
        uiListLen = m_usTriangles * 3;
    } else {
        kStream.m_pkOstr->WriteArray(m_pusStripLengths, m_usStrips);
        uiListLen = NiSkinPartition_Partition_GetStripLengthSum(this);
    }
    unsigned char bHasList = m_pusTriList != 0;
    kStream.m_pkOstr->Write(bHasList);
    if (bHasList)
        kStream.m_pkOstr->WriteArray(m_pusTriList, uiListLen);

    unsigned char bHasPalette = m_pucBonePalette != 0;
    kStream.m_pkOstr->Write(bHasPalette);
    if (bHasPalette)
        kStream.m_pkOstr->WriteArray(m_pucBonePalette, uiInteractions);

    kStream.m_pkOstr->Write(m_ucLODLevel);
    kStream.m_pkOstr->Write(m_bGlobalVB);
    kStream.m_pkOstr->Write(uiVertexDesc);

    BSGraphics_TriShapeDataAccess* ptda = BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer, pRendererData, true);
    kStream.m_pkOstr->WriteArray(ptda->Data(), m_usTriangles * 3);
    BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, ptda);

    bool hasAdditionalData = spSegmentData != 0;
    kStream.m_pkOstr->Write(hasAdditionalData);
    if (spSegmentData)
        spSegmentData->methods->SaveBinary(spSegmentData, kStream);
}
}   // namespace ns_NiSkinPartition_Partition_SaveBinary

// @f4 0x141bcb760  gamebryo/corelibs/nimain/NiSkinPartition.cpp:1010
namespace ns_NiSkinPartition_Partition_IsEqual {
class BSGeometrySegmentData;


class NiSkinPartition
{
public:
    class Partition
    {
    public:
        bool IsEqual(Partition const& kPartition);
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                    // 0x00
        unsigned __int64 uiVertexDesc;          // 0x08
        NiPointer<BSGeometrySegmentData> spSegmentData; // 0x10
        unsigned short* m_pusBones;             // 0x18
        float* m_pfWeights;                     // 0x20
        unsigned short* m_pusVertexMap;         // 0x28
        unsigned char* m_pucBonePalette;        // 0x30
        unsigned short* m_pusTriList;           // 0x38
        unsigned short* m_pusStripLengths;      // 0x40
        unsigned short m_usVertices;            // 0x48
        unsigned short m_usTriangles;           // 0x4a
        unsigned short m_usBones;               // 0x4c
        unsigned short m_usStrips;              // 0x4e
        unsigned short m_usBonesPerVertex;      // 0x50
        unsigned char m_ucLODLevel;             // 0x52
        bool m_bGlobalVB;                       // 0x53
    };
};

// src: PC_PDB_2019 0x141bcb760
bool NiSkinPartition::Partition::IsEqual(Partition const& kPartition)
{
    if (m_usVertices != kPartition.m_usVertices)
        return false;
    if (m_usTriangles != kPartition.m_usTriangles)
        return false;
    if (m_usBones != kPartition.m_usBones)
        return false;
    if (m_usStrips != kPartition.m_usStrips)
        return false;
    if (m_usBonesPerVertex != kPartition.m_usBonesPerVertex)
        return false;

    if (memcmp(m_pusBones, kPartition.m_pusBones, m_usBones * sizeof(unsigned short)) != 0)
        return false;
    if (memcmp(m_pusVertexMap, kPartition.m_pusVertexMap, m_usVertices * sizeof(unsigned short)) != 0)
        return false;
    unsigned int uiInteractions = m_usBonesPerVertex * m_usVertices;
    if (memcmp(m_pfWeights, kPartition.m_pfWeights, uiInteractions * sizeof(float)) != 0)
        return false;

    if (m_usStrips == 0)
    {
        if (memcmp(m_pusTriList, kPartition.m_pusTriList, m_usTriangles * (3 * sizeof(unsigned short))) != 0)
            return false;
    }
    else
    {
        if (memcmp(m_pusStripLengths, kPartition.m_pusStripLengths, m_usStrips * sizeof(unsigned short)) != 0)
            return false;
        if (memcmp(m_pusTriList, kPartition.m_pusTriList, GetStripLengthSum() * sizeof(unsigned short)) != 0)
            return false;
    }

    if ((m_pucBonePalette == NULL) != (kPartition.m_pucBonePalette == NULL))
        return false;
    if (m_pucBonePalette != NULL)
    {
        if (memcmp(m_pucBonePalette, kPartition.m_pucBonePalette, uiInteractions) != 0)
            return false;
    }
    return true;
}
}   // namespace ns_NiSkinPartition_Partition_IsEqual

// @f4 0x141bcb8e0  gamebryo/corelibs/nimain/NiSkinPartition.cpp:477
namespace ns_NiSkinPartition_Partition_PostPrecache {
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct Partition {
    uint8_t unk00[0x20];
    void* m_pfWeights;
    void* m_pusVertexMap;
    void* m_pucBonePalette;
    void* m_pusTriList;
};

extern "C" void NiSkinPartition_Partition_PostPrecache(Partition* self, bool bKeepTriList)
{
    NiFree_NiMemoryDefines(self->m_pfWeights);
    self->m_pfWeights = nullptr;
    if (bKeepTriList == 0) {
        NiFree_NiMemoryDefines(self->m_pusVertexMap);
        self->m_pusVertexMap = nullptr;
    }
    NiFree_NiMemoryDefines(self->m_pucBonePalette);
    self->m_pucBonePalette = nullptr;
    if (bKeepTriList == 0) {
        NiFree_NiMemoryDefines(self->m_pusTriList);
        self->m_pusTriList = nullptr;
    }
}
}   // namespace ns_NiSkinPartition_Partition_PostPrecache

// @f4 0x141bcb950  gamebryo/corelibs/nimain/NiSkinPartition.cpp:803
namespace ns_NiSkinPartition_Partition_GetStripLengthSum {
// src: PC_PDB_2019 0x141bcb950
// Gamebryo/CoreLibs/NiMain/NiSkinPartition.cpp

class NiSkinPartition
{
public:
    class Partition
    {
    public:
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                    // +0x00
        unsigned __int64 uiVertexDesc;          // +0x08
        void* spSegmentData;                    // +0x10
        unsigned short* m_pusBones;             // +0x18
        float* m_pfWeights;                     // +0x20
        unsigned short* m_pusVertexMap;         // +0x28
        unsigned char* m_pucBonePalette;        // +0x30
        unsigned short* m_pusTriList;           // +0x38
        unsigned short* m_pusStripLengths;      // +0x40
        unsigned short m_usVertices;            // +0x48
        unsigned short m_usTriangles;           // +0x4a
        unsigned short m_usBones;               // +0x4c
        unsigned short m_usStrips;              // +0x4e
        unsigned short m_usBonesPerVertex;      // +0x50
        unsigned char m_ucLODLevel;             // +0x52
        bool m_bGlobalVB;                       // +0x53
    };
};

unsigned int NiSkinPartition::Partition::GetStripLengthSum() const
{
    unsigned int uiStripLengthSum = 0;
    for (unsigned int i = 0; i < m_usStrips; ++i)
        uiStripLengthSum += m_pusStripLengths[i];
    return uiStripLengthSum;
}
}   // namespace ns_NiSkinPartition_Partition_GetStripLengthSum

// @f4 0x141bcba30  gamebryo/corelibs/nimain/NiSkinPartition.cpp:1118
namespace ns_NiSkinPartition_ctor {
struct NiSkinPartition
{
	void** pVtable;
	char pad08[0x8];
	unsigned int m_uiPartitions;
	char pad14[0x4];
	unsigned __int64 m_pkPartitions;
	unsigned __int64 pPositions;
};
extern void* NiSkinPartition_vftable[];
void NiObject_ctor(NiSkinPartition* apThis);

NiSkinPartition* NiSkinPartition_ctor(NiSkinPartition* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiSkinPartition_vftable;
	apThis->m_pkPartitions = 0;
	apThis->m_uiPartitions = 0;
	apThis->pPositions = 0;
	return apThis;
}
}   // namespace ns_NiSkinPartition_ctor

// @f4 0x141bcba70  gamebryo/corelibs/nimain/NiSkinPartition.cpp:1129
namespace ns_NiSkinPartition_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;extern void* NiSkinPartition_vftable[];extern void* NiRefObject_vftable[];extern long NiRefObject_ms_uiObjects;struct Header{int count;int unknown;};struct Element{void* pRendererData;void* uiVertexDesc;void* spSegmentData;void* m_pusBones;void* m_pfWeights;void* m_pusVertexMap;void* m_pucBonePalette;void* m_pusTriList;void* m_pusStripLengths;void* field48;void* field50;void NiSkinPartition_Partition_dtor();};struct NiSkinPartition{void* vtable;void* field08;void* field10;Element* m_pkPartitions;void NiSkinPartition_dtor();};void NiSkinPartition::NiSkinPartition_dtor(){vtable=NiSkinPartition_vftable;Element* data=m_pkPartitions;if(data){Header* header=reinterpret_cast<Header*>(data)-1;int count=header->count;Element* end=data+count;for(--count;count>=0;--count)(--end)->NiSkinPartition_Partition_dtor();if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(header,false);}vtable=NiRefObject_vftable;_InterlockedDecrement(&NiRefObject_ms_uiObjects);}
}   // namespace ns_NiSkinPartition_dtor

// @f4 0x141bcbb20  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2067
namespace ns_NiSkinPartition_ReplacePartitions {
// The game's shared allocator state and scrap heap.  src: modding community
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, uint32_t flags);
extern "C" void NiSkinPartition_Partition_dtor(void* element);

// One element of the managed array; only its stride is known here.  src: 0x58-byte stride in the destructor loop
struct Partition {
    uint8_t bytes[0x58];
};

// A heap block holding a counted array: the count precedes the elements.  src: RTTI (BSTArray)
struct ArrayBlock {
    int32_t count;   // 0x00
    uint32_t pad;    // 0x04
    Partition items[1]; // 0x08
};

// Owner of the counted array, kept as a pointer and a cached count.  src: PDB 1.10.155 (name) (layout from the stores)
struct NiSkinPartition {
    uint64_t pad00[2]; // 0x00
    int32_t m_uiPartitions;     // 0x10
    uint32_t pad14;    // 0x14
    Partition* m_pkPartitions;     // 0x18
    void ReplacePartitions(Partition* data, unsigned int count);
};

void NiSkinPartition::ReplacePartitions(Partition* pkPartitions, unsigned int uiPartitions)
{
    if (m_pkPartitions != NULL) {
        ArrayBlock* block = (ArrayBlock*)((char*)m_pkPartitions - 8);
        int32_t n = block->count;
        Partition* end = m_pkPartitions + n;
        while (--n >= 0) {
            NiSkinPartition_Partition_dtor(--end);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
    m_uiPartitions = uiPartitions;
    m_pkPartitions = pkPartitions;
}
}   // namespace ns_NiSkinPartition_ReplacePartitions

// @f4 0x141bcbc30  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2620
namespace ns_NiSkinPartition_GetLevelActive {

namespace BSGraphics { class TriShape; }
class NiSkinPartition : public NiObject {
public:
    struct Partition {
        BSGraphics::TriShape* pRendererData;
        uint64_t uiVertexDesc;
        NiObject* spSegmentData;
        uint16_t* m_pusBones;
        float* m_pfWeights;
        uint16_t* m_pusVertexMap;
        uint8_t* m_pucBonePalette;
        uint16_t* m_pusTriList;
        uint16_t* m_pusStripLengths;
        uint16_t m_usVertices, m_usTriangles, m_usBones, m_usStrips, m_usBonesPerVertex;
        uint8_t m_ucLODLevel;
        bool m_bGlobalVB;
    };

    unsigned int m_uiPartitions;
    Partition* m_pkPartitions;
    bool GetLevelActive(unsigned int mode, unsigned int level);
};

extern "C" const bool NiSkinPartition_Partition_bPartitionActiveTableS[2][4][3];

// src: PC_PDB_2019 0x141bcbc30
bool NiSkinPartition::GetLevelActive(unsigned int auiSingleLevelLOD, unsigned int auiLODIndex)
{
    bool active = false;
    for (unsigned int uipartition = 0; uipartition < m_uiPartitions; ++uipartition) {
        const Partition& partition = m_pkPartitions[uipartition];
        if (NiSkinPartition_Partition_bPartitionActiveTableS[auiSingleLevelLOD][auiLODIndex][partition.m_ucLODLevel]) {
            active = true;
            break;
        }
    }
    return active;
}
}   // namespace ns_NiSkinPartition_GetLevelActive

// @f4 0x141bcbc90  gamebryo/corelibs/nimain/NiSkinPartition.cpp:232
struct NiSkinPartition {
struct BoneSet {
    const uint16_t* m_pBase;
    uint32_t m_uiAlloced;
    uint32_t size;

    bool NiSkinPartition_BoneSet_Contains(const BoneSet& kThat) const;
};
};

bool NiSkinPartition::BoneSet::NiSkinPartition_BoneSet_Contains(const NiSkinPartition::BoneSet& kThat) const
{
    uint32_t uiThis = 0;
    for (uint32_t uiThat = 0; uiThat < kThat.size; ++uiThat) {
        while (uiThis < size && m_pBase[uiThis] < kThat.m_pBase[uiThat]) {
            ++uiThis;
        }
        if (uiThis == size || m_pBase[uiThis] != kThat.m_pBase[uiThat]) {
            return false;
        }
        ++uiThis;
    }
    return true;
}

// @f4 0x141bcbd30  gamebryo/corelibs/nimain/NiSkinPartition.cpp:259
namespace ns_NiSkinPartition_BoneSet_MergedSize {
// src: PC_PDB_2019 0x141bcbd30
template <class T>
class NiTPrimitiveSet
{
protected:
    // src: reasoned names for the backing array, capacity, and element count
    T* m_pElements;
    unsigned int m_uiCapacity;
    unsigned int m_uiSize;
};

// src: PC_PDB_2019 0x141bcbd30
class NiSkinPartition
{
public:
    class BoneSet : public NiTPrimitiveSet<unsigned short>
    {
    public:
        unsigned int MergedSize(const BoneSet& kThat) const;

    private:
        int iWValue;
    };
};

// src: PC_PDB_2019 0x141bcbd30
unsigned int NiSkinPartition::BoneSet::MergedSize(const BoneSet& kThat) const
{
    const unsigned int endBone = UINT16_MAX;
    unsigned int thatIndex = 0;
    unsigned int thisIndex = 0;
    unsigned int uiMergeSize = 0;
    unsigned short thisBone = m_pElements[thisIndex];
    unsigned int thatBone = kThat.m_pElements[thatIndex];

    // Q14: Keep the explicit next indices and compare the widened right-hand value as a bone index.
    while (thisBone != endBone || static_cast<unsigned short>(thatBone) != endBone)
    {
        const unsigned short thatBoneIndex = static_cast<unsigned short>(thatBone);
        if (thatBoneIndex < thisBone)
        {
            const unsigned int nextIndex = thatIndex + 1;
            thatBone = nextIndex < kThat.m_uiSize ? kThat.m_pElements[nextIndex] : endBone;
            thatIndex = nextIndex;
        }
        else
        {
            if (thatBoneIndex == thisBone)
            {
                const unsigned int nextIndex = thatIndex + 1;
                thatBone = nextIndex < kThat.m_uiSize ? kThat.m_pElements[nextIndex] : endBone;
                thatIndex = nextIndex;
            }
            const unsigned int nextIndex = thisIndex + 1;
            thisBone = nextIndex < m_uiSize ? m_pElements[nextIndex] : static_cast<unsigned short>(endBone);
            thisIndex = nextIndex;
        }
        ++uiMergeSize;
    }

    return uiMergeSize;
}
}   // namespace ns_NiSkinPartition_BoneSet_MergedSize

// @f4 0x141bcbde0  gamebryo/corelibs/nimain/NiSkinPartition.cpp:274
namespace ns_NiSkinPartition_BoneSet_Merge {
void* NiMalloc(size_t size);
void NiFree(void* memory);

class NiSkinPartition {
public:
    class BoneSet {
    public:
        void Merge(const BoneSet& other);

    private:
        unsigned int GetBone(unsigned int index) const
        {
            return index < m_uiUsed ? m_pBase[index] : 0xffff;
        }

        unsigned short* m_pBase;
        unsigned int m_uiAlloced;
        unsigned int m_uiUsed;
    };
};

// src: PC_PDB_2019 0x141bcbde0
void NiSkinPartition::BoneSet::Merge(const BoneSet& kThat)
{
    const unsigned short end = 0xffff;
    // An empty set stores the end marker at its first slot.
    unsigned short leftBone = m_pBase[0];
    unsigned int rightBone = kThat.m_pBase[0];
    unsigned int right = 0;
    unsigned int left = 0;
    unsigned int uiMergeSize = 0;
    const unsigned int uiNewAlloced = m_uiUsed + kThat.m_uiUsed;
    unsigned short* pusNewBase = static_cast<unsigned short*>(NiMalloc(uiNewAlloced * sizeof(unsigned short)));

    while (leftBone != end || static_cast<unsigned short>(rightBone) != end) {
        unsigned short bone;
        if (static_cast<unsigned short>(rightBone) < leftBone) {
            bone = static_cast<unsigned short>(rightBone);
            rightBone = kThat.GetBone(++right);
        } else {
            bone = leftBone;
            if (static_cast<unsigned short>(rightBone) == leftBone)
                rightBone = kThat.GetBone(++right);
            leftBone = static_cast<unsigned short>(GetBone(++left));
        }
        pusNewBase[uiMergeSize++] = bone;
    }

    NiFree(m_pBase);
    m_uiAlloced = uiNewAlloced;
    m_pBase = pusNewBase;
    m_uiUsed = uiMergeSize;
}
}   // namespace ns_NiSkinPartition_BoneSet_Merge

// @f4 0x141bcbf00  gamebryo/corelibs/nimain/NiSkinPartition.cpp:298
namespace ns_NiSkinPartition_BoneSet_ContainsTriangle {
// The compare function handed to bsearch.  src: reasoned name
extern "C" char NiSkinPartition_BoneSet_CompareBones[];

// The table scanned by the searches.  src: reasoned name
struct SearchSet {
    char pad00[0x0c];
    uint32_t count;    // +0x0c
    void* data;        // +0x00
};

// One group of keys to look up.  src: reasoned name
struct VertexInteractions {
    void* m_pBase;     // +0x00
    char pad08[4];
    uint32_t m_uiUsed;    // +0x0c
};

// The lookup state.  src: reasoned name
struct BoneSet {
    void* m_pBase;      // +0x00
    char pad08[4];
    uint32_t m_uiUsed;    // +0x0c
    bool ContainsTriangle(const uint16_t* keys, const VertexInteractions* groups);
};

extern "C" __declspec(dllimport) void* __cdecl bsearch(const void* key, const void* base, size_t count,
                                            size_t width, int (__cdecl* compare)(const void*, const void*));

// Tells whether every key of the three groups is present in the value table.
// src: PDB 1.10.155 (name)
bool BoneSet::ContainsTriangle(const uint16_t* pusTriangle, const VertexInteractions* pkVertex)
{
    for (uint32_t v = 0; v < 3; ++v) {
        const VertexInteractions* group = &pkVertex[pusTriangle[v]];
        uint32_t m_uiUsed = group->m_uiUsed;

        uint32_t j = 0;
        if (m_uiUsed != 0) {
            uint64_t offset = 0;
            do {
                uint16_t key = *(const uint16_t*)((const char*)group->m_pBase + offset);
                if (bsearch(&key, m_pBase, this->m_uiUsed, 2,
                            (int (__cdecl*)(const void*, const void*))(void*)NiSkinPartition_BoneSet_CompareBones) == NULL)
                    return false;
                ++j;
                offset += 8;
            } while (j < m_uiUsed);
        }
    }

    return true;
}
}   // namespace ns_NiSkinPartition_BoneSet_ContainsTriangle

// @f4 0x141bcbfd0  gamebryo/corelibs/nimain/NiSkinPartition.cpp:313
namespace ns_NiSkinPartition_BoneSet_ContainsVertex {
int __cdecl NiSkinPartition_BoneSet_CompareBones(const void* a, const void* b);

struct Interaction
{
    uint16_t id;
    char pad[6];
};

struct BoneSet
{
    uint16_t* m_pBase;             // 0x00
    char pad08[4];
    uint32_t m_uiUsed;              // 0x0c
};

struct VertexInteractions
{
    Interaction* m_pBase;      // 0x00
    char pad08[4];
    uint32_t m_uiUsed;              // 0x0c
};

bool NiSkinPartition_BoneSet_ContainsVertex(BoneSet* sorted, VertexInteractions* kVertex)
{
    uint32_t uiVertexBones = kVertex->m_uiUsed;
    uint32_t b = 0;
    if (uiVertexBones)
    {
        uint64_t offset = b;
        do
        {
            uint16_t usBone = *(uint16_t*)((char*)kVertex->m_pBase + offset);
            if (!bsearch(&usBone, sorted->m_pBase, sorted->m_uiUsed, sizeof(uint16_t), NiSkinPartition_BoneSet_CompareBones))
                return false;
            ++b;
            offset += sizeof(Interaction);
        } while (b < uiVertexBones);
    }
    return true;
}
}   // namespace ns_NiSkinPartition_BoneSet_ContainsVertex

// @f4 0x141bcc080  gamebryo/corelibs/nimain/NiSkinPartition.cpp:343
namespace ns_NiSkinPartition_BoneSet_CompareBones {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned short m0; // +0x0
};


int NiSkinPartition_BoneSet_CompareBones(Object* pv0, Object2* pv1)
{
    if (pv0->m0 < pv1->m0)
    {
        return -1;
    }
    return (pv0->m0 > pv1->m0);
}
}   // namespace ns_NiSkinPartition_BoneSet_CompareBones

// @f4 0x141bcc150  gamebryo/corelibs/nimain/NiSkinPartition.cpp:132
struct WeightEntry {
    uint8_t unk00[4];
    float m_fWeight;
};

struct NiSkinPartition_VertexInteractions {
    WeightEntry* m_pBase;
    uint8_t unk08[4];
    uint32_t m_uiUsed;
};

void NiSkinPartition_VertexInteractions_Unitize(NiSkinPartition_VertexInteractions* list)
{
    float fWeightSum = 0.0f;
    uint32_t i = 0;
    for (; i < list->m_uiUsed; ++i)
        fWeightSum += list->m_pBase[i].m_fWeight;

    float fScale = 1.0f / fWeightSum;

    for (uint32_t j = 0; j < list->m_uiUsed; ++j)
        list->m_pBase[j].m_fWeight *= fScale;
}

// @f4 0x141bcc3b0  gamebryo/corelibs/nimain/NiSkinPartition.cpp:423
struct TriangleSet
{
    uint16_t* m_pBase;
    uint32_t m_uiAlloced;
    uint32_t m_uiUsed;

    void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(uint32_t newCapacity);
    void AddTriangles(uint32_t uiPartition, const uint32_t* puiTriangleToPartition, uint32_t uiTriangles);
};

void TriangleSet::AddTriangles(uint32_t uiPartition, const uint32_t* puiTriangleToPartition, uint32_t uiTriangles)
{
    for (uint32_t t = 0; t < uiTriangles; ++t)
    {
        if (puiTriangleToPartition[t] == uiPartition)
        {
            if (m_uiUsed == m_uiAlloced)
            {
                uint32_t newCapacity = m_uiAlloced ? m_uiAlloced * 2 : 1;
                NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(newCapacity);
            }
            m_pBase[m_uiUsed] = (uint16_t)t;
            ++m_uiUsed;
        }
    }
}

// @f4 0x141bcc450  gamebryo/corelibs/nimain/NiStream.inl:28
namespace ns_NiStreamLoadBinary_unsigned_char_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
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
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint8_t>(NiStream& kStream, uint8_t* pValue, uint32_t uiNumEls)
{
    NiBinaryStreamLoad(*kStream.m_pkIstr, pValue, uiNumEls);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_char_uint

// @f4 0x141bcc480  gamebryo/corelibs/nimain/NiStream.inl:55
namespace ns_NiStreamSaveBinary_unsigned_char_uint {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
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
    NiBinaryStreamSave(*stream.m_pkOstr, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.m_pkOstr, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.m_pkIstr, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint8_t>(NiStream& arStream, uint8_t* apValue, uint32_t auiNumEls)
{
    NiBinaryStreamSave(*arStream.m_pkOstr, apValue, auiNumEls);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_char_uint

// @f4 0x141bcc4c0
namespace ns_NiSkinPartition_Partition_vector_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct Partition
{
    std::aligned_storage<0x58, 8>::type entryState;

    void* NiSkinPartition_Partition_vector_deleting_dtor(unsigned deletionFlags);
};

void NiSkinPartition_Partition_dtor(Partition* entry);

struct ArrayAllocation
{
    int32_t count;
    uint32_t reserved;
};

void* Partition::NiSkinPartition_Partition_vector_deleting_dtor(unsigned deletionFlags)
{
    const unsigned freeStorage = 1;
    const unsigned destroyArray = 2;
    if (deletionFlags & destroyArray)
    {
        ArrayAllocation* allocation = reinterpret_cast<ArrayAllocation*>(this) - 1;
        int32_t remaining = allocation->count;
        Partition* end = this + remaining;
        while (--remaining >= 0)
            NiSkinPartition_Partition_dtor(--end);

        if (deletionFlags & freeStorage)
            ReleaseMemory(allocation);
        return allocation;
    }

    NiSkinPartition_Partition_dtor(this);
    if (deletionFlags & freeStorage)
        ReleaseMemory(this);
    return this;
}
}   // namespace ns_NiSkinPartition_Partition_vector_deleting_dtor

// @f4 0x141bcc5b0
struct Object;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiSkinPartition_dtor(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Object* NiSkinPartition_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    NiSkinPartition_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x141bcc610  gamebryo/corelibs/nimain/nitset.inl:73
struct U16Array
{
    uint16_t* m_pBase;
    uint32_t m_uiAlloced;
    uint32_t m_uiUsed;

    void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(uint32_t newCapacity);
    void Push(const uint16_t* value);
};

void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Add(U16Array* self, const uint16_t* element)
{
    if (self->m_uiUsed == self->m_uiAlloced)
    {
        uint32_t newCapacity = self->m_uiAlloced ? self->m_uiAlloced * 2 : 1;
        self->NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(newCapacity);
    }
    self->m_pBase[self->m_uiUsed] = *element;
    ++self->m_uiUsed;
}

// @f4 0x141bcc6f0  gamebryo/corelibs/nimain/NiSkinPartition.h:45
namespace ns_NiSkinPartition_GetRTTI {
extern const NiRTTI NiSkinPartition_ms_RTTI;

class NiSkinPartition {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSkinPartition::GetRTTI() const
{
    return &NiSkinPartition_ms_RTTI;
}
}   // namespace ns_NiSkinPartition_GetRTTI

// @f4 0x141bcc700  gamebryo/corelibs/nimain/nitset.inl:43
namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_GetSize {
struct NiTSet_unsigned_short_NiTMallocInterface_unsigned_short
{
    uint8_t unk00[0xC];
    uint32_t m_uiUsed; // 0x0C
};

// Returns the 32-bit field at offset 0xC.
uint32_t NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_GetSize(const NiTSet_unsigned_short_NiTMallocInterface_unsigned_short* object)
{
    return object->m_uiUsed;
}
}   // namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_GetSize

// @f4 0x141bcc710  gamebryo/corelibs/nimain/nitset.inl:43
struct UnknownRecord
{
    int unk00;
    int unk04;
    int m_uiAlloced;
    int m_uiUsed;
};
int NiTSet_GetSize_NiSkinPartition(const UnknownRecord* record)
{
    return record->m_uiUsed;
}

// @f4 0x141bcc720  gamebryo/corelibs/nimain/nitset.inl:127
struct PtrArray
{
    void** m_pBase;
    uint32_t m_uiAlloced;
    uint32_t m_uiUsed;
};

void NiTSet_OrderedRemoveAt(PtrArray* array, uint32_t uiIndex)
{
    uint32_t count = array->m_uiUsed - 1;
    while (uiIndex < count)
    {
        void** data = array->m_pBase;
        uint32_t next = uiIndex + 1;
        data[uiIndex] = data[next];
        uiIndex = next;
        count = array->m_uiUsed - 1;
    }
    --array->m_uiUsed;
}

// @f4 0x141bcc760  gamebryo/corelibs/nimain/NiSkinPartition.h:89
struct NiSkinPartition_Partition {
    uint64_t pRendererData;
    uint64_t uiVertexDesc;
    uint64_t spSegmentData;
    uint64_t m_pusBones;
    uint64_t m_pfWeights;
    uint64_t m_pusVertexMap;
    uint64_t m_pucBonePalette;
    uint64_t m_pusTriList;
    uint64_t m_pusStripLengths;
    uint64_t unk48;
    uint16_t m_usBonesPerVertex;
    uint8_t m_ucLODLevel;
    uint8_t m_bGlobalVB;
};

unsigned int NiSkinPartition_Partition_QGlobalVB(NiSkinPartition_Partition* self) {
    return self->m_bGlobalVB;
}

// @f4 0x141bcc770  gamebryo/corelibs/nimain/nitset.inl:192
namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct NiTSet_unsigned_short_NiTMallocInterface_unsigned_short {
    uint16_t* m_pBase;
    uint32_t m_uiAlloced;
    uint32_t m_uiUsed;
};

extern "C" void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(NiTSet_unsigned_short_NiTMallocInterface_unsigned_short* self, uint32_t uiNewSize)
{
    if (uiNewSize == self->m_uiAlloced) {
        return;
    }
    uint16_t* pNewBase;
    uint32_t i;
    if (uiNewSize != 0) {
        pNewBase = static_cast<uint16_t*>(NiMalloc_uint64(static_cast<uint64_t>(uiNewSize) * 2));
        i = 0;
        if (self->m_uiUsed > 0) {
            do {
                uint32_t idx = i;
                ++i;
                pNewBase[idx] = self->m_pBase[idx];
            } while (i < self->m_uiUsed);
        }
    } else {
        i = 0;
        pNewBase = nullptr;
    }
    NiFree_NiMemoryDefines(self->m_pBase);
    self->m_pBase = pNewBase;
    self->m_uiAlloced = uiNewSize;
}
}   // namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc

// @f4 0x142aefbd0  gamebryo/corelibs/nimain/NiSkinPartition.cpp:38
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSkinPartition_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSkinPartition type by name.  src: STRING "NiSkinPartition"
void init_NiSkinPartition_ms_RTTI()
{
    NiRTTI_ctor(&NiSkinPartition_ms_RTTI, "NiSkinPartition", &NiObject_ms_RTTI);
}
