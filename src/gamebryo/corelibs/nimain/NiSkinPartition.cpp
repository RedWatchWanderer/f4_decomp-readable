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

// @f4 0x141bca800
namespace ns_NiSkinPartition_LinkObject {
void NiObject_LinkObject();

void NiSkinPartition_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiSkinPartition_LinkObject

// @f4 0x141bca810
namespace ns_NiSkinPartition_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiSkinPartition_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiSkinPartition_RegisterStreamables

// @f4 0x141bca820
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
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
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
        const unsigned char* vertexData;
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
        BSGraphics::TriShape* shape;
        unsigned __int64 vertexDesc;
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
        unsigned int uistride = static_cast<unsigned int>((m_pkPartitions->vertexDesc << 2) & 0x3c);
        unsigned int uivertexdatasize = uistride * uiVertexCount;
        kStream.m_pkOstr->Write(uivertexdatasize);
        kStream.m_pkOstr->Write(uistride);
        kStream.m_pkOstr->Write(m_pkPartitions->vertexDesc);
        BSGraphics::TriShapeDataAccess* access = BSGraphics_gRenderer.GetTriShapeDataAccess(m_pkPartitions->shape, true);
        kStream.m_pkOstr->WriteArray(access->vertexData, uivertexdatasize);
        BSGraphics_gRenderer.ReleaseTriShapeDataAccess(access);
        for (unsigned int i = 0; i < m_uiPartitions; ++i)
            m_pkPartitions[i].SaveBinary(kStream, uiVertexCount);
    }
}
}   // namespace ns_NiSkinPartition_SaveBinary

// @f4 0x141bca970
namespace ns_NiSkinPartition_IsEqual {
// NiSkinPartition equality: the base NiObject comparison, the partition count, then every
// partition's scalars, bones, vertex map, weights, triangles or strips, and bone palette.

class NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    void* m_pUnk08;                         // 0x08
};

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        unsigned int GetStripLengthSum() const;

        void* pRendererData;                // 0x00
        unsigned __int64 uiVertexDesc;      // 0x08
        void* pSegmentData;                 // 0x10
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

    unsigned int ui = 0;
    if (uiPartitions != 0)
    {
        Partition* pkThis = m_pkPartitions;
        Partition* pkOther = pkPart->m_pkPartitions;
        while (ui < uiPartitions)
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

            ui++;
            pkOther++;
            pkThis++;
        }
    }

    return true;
}
}   // namespace ns_NiSkinPartition_IsEqual

// @f4 0x141bcac50
namespace ns_NiSkinPartition_Partition_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7(void*);
};


extern Object3* IRendererResourceManager_pInstance;
void NiFree_NiMemoryDefines(void*);

void NiSkinPartition_Partition_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    NiFree_NiMemoryDefines(apArg1->m18);
    NiFree_NiMemoryDefines(apArg1->m20);
    NiFree_NiMemoryDefines(apArg1->m28);
    NiFree_NiMemoryDefines(apArg1->m30);
    NiFree_NiMemoryDefines(apArg1->m38);
    NiFree_NiMemoryDefines(apArg1->m40);
    if (apArg1->m0 != 0)
    {
        IRendererResourceManager_pInstance->vf7(apArg1->m0);
        apArg1->m0 = 0;
    }
    if (apArg1->m10 != 0)
    {
        Object2* value10 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value10->vf1();
        }
    }
}
}   // namespace ns_NiSkinPartition_Partition_dtor

// @f4 0x141bcb3f0
namespace ns_NiSkinPartition_Partition_SaveBinary {
struct BinaryOutput {
    struct Methods {
        void* unknown[6];
        size_t (*write)(BinaryOutput*, const void*, size_t);
    };
    const Methods* methods;
    size_t position;

    void WriteBytes(const void* data, uint32_t bytes) {
        position += methods->write(this, data, bytes);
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
    BinaryOutput* output;
};
struct PartitionObject {
    struct Methods {
        void* unknown[30];
        void (*saveBinary)(PartitionObject*, NiStream&);
    };
    const Methods* methods;
};
struct Renderer;
struct IndexBuffer;
struct MappedIndices {
    void* resource;
    uint8_t unknown08[0x18];
    uint32_t offset;
    const uint8_t* base;
    const uint8_t* local;
    const uint16_t* Data() const {
        return reinterpret_cast<const uint16_t*>(resource ? base + offset : local);
    }
};
extern Renderer BSGraphics_gRenderer;
MappedIndices* BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(Renderer*, IndexBuffer*, bool readOnly);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(Renderer*, MappedIndices*);

struct NiSkinPartition {
    struct Partition {
        IndexBuffer* triangleBuffer;
        uint64_t vertexDesc;
        PartitionObject* additionalData;
        uint16_t* bones;
        float* weights;
        uint16_t* vertexMap;
        uint8_t* boneIndices;
        uint16_t* indices;
        uint16_t* stripLengths;
        uint16_t vertexCount, triangleCount, boneCount, stripCount, bonesPerVertex;
        uint8_t lodLevel, globalVertexBuffer;

        void SaveBinary(NiStream& stream, uint32_t) const;
    };
};
static_assert(sizeof(NiSkinPartition::Partition) == 0x58, "partition stride");
uint32_t NiSkinPartition_Partition_GetStripLengthSum(const NiSkinPartition::Partition* partition);

// src: NiSkinPartition RTTI and its save routine, which visits each 0x58-byte partition.
void NiSkinPartition::Partition::SaveBinary(NiStream& stream, uint32_t) const
{
    stream.output->Write(vertexCount);
    stream.output->Write(triangleCount);
    stream.output->Write(boneCount);
    stream.output->Write(stripCount);
    stream.output->Write(bonesPerVertex);
    stream.output->WriteArray(bones, boneCount);

    bool hasVertexMap = vertexMap != 0;
    stream.output->Write(hasVertexMap);
    if (hasVertexMap)
        stream.output->WriteArray(vertexMap, vertexCount);

    const uint32_t weightCount = static_cast<uint32_t>(vertexCount) * bonesPerVertex;
    bool hasWeights = weights != 0;
    stream.output->Write(hasWeights);
    if (hasWeights)
        stream.output->WriteArray(weights, weightCount);

    uint32_t indexCount;
    if (stripCount == 0) {
        indexCount = triangleCount * 3;
    } else {
        stream.output->WriteArray(stripLengths, stripCount);
        indexCount = NiSkinPartition_Partition_GetStripLengthSum(this);
    }
    bool hasIndices = indices != 0;
    stream.output->Write(hasIndices);
    if (hasIndices)
        stream.output->WriteArray(indices, indexCount);

    bool hasBoneIndices = boneIndices != 0;
    stream.output->Write(hasBoneIndices);
    if (hasBoneIndices)
        stream.output->WriteArray(boneIndices, weightCount);

    stream.output->Write(lodLevel);
    stream.output->Write(globalVertexBuffer);
    stream.output->Write(vertexDesc);

    MappedIndices* mapped = BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer, triangleBuffer, true);
    stream.output->WriteArray(mapped->Data(), triangleCount * 3);
    BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, mapped);

    bool hasAdditionalData = additionalData != 0;
    stream.output->Write(hasAdditionalData);
    if (additionalData)
        additionalData->methods->saveBinary(additionalData, stream);
}
}   // namespace ns_NiSkinPartition_Partition_SaveBinary

// @f4 0x141bcb760
namespace ns_NiSkinPartition_Partition_IsEqual {
class BSGeometrySegmentData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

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
    unsigned int uiBoneCount = m_usBonesPerVertex * m_usVertices;
    if (memcmp(m_pfWeights, kPartition.m_pfWeights, uiBoneCount * sizeof(float)) != 0)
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
        if (memcmp(m_pucBonePalette, kPartition.m_pucBonePalette, uiBoneCount) != 0)
            return false;
    }
    return true;
}
}   // namespace ns_NiSkinPartition_Partition_IsEqual

// @f4 0x141bcb8e0
namespace ns_NiSkinPartition_Partition_PostPrecache {
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct Cls {
    uint8_t unk00[0x20];
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

extern "C" void NiSkinPartition_Partition_PostPrecache(Cls* self, uint8_t flag)
{
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    if (flag == 0) {
        NiFree_NiMemoryDefines(self->unk28);
        self->unk28 = nullptr;
    }
    NiFree_NiMemoryDefines(self->unk30);
    self->unk30 = nullptr;
    if (flag == 0) {
        NiFree_NiMemoryDefines(self->unk38);
        self->unk38 = nullptr;
    }
}
}   // namespace ns_NiSkinPartition_Partition_PostPrecache

// @f4 0x141bcb950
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
    unsigned int uiSum = 0;
    for (unsigned int i = 0; i < m_usStrips; ++i)
        uiSum += m_pusStripLengths[i];
    return uiSum;
}
}   // namespace ns_NiSkinPartition_Partition_GetStripLengthSum

// @f4 0x141bcba30
namespace ns_NiSkinPartition_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
};
extern void* NiSkinPartition_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiSkinPartition_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiSkinPartition_vftable;
	apThis->u18 = 0;
	apThis->u10 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_NiSkinPartition_ctor

// @f4 0x141bcba70
namespace ns_NiSkinPartition_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;extern void* NiSkinPartition_vftable[];extern void* NiRefObject_vftable[];extern long NiRefObject_ms_uiObjects;struct Header{int count;int unknown;};struct Element{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void NiSkinPartition_Partition_dtor();};struct Object{void* vtable;void* field08;void* field10;Element* keys;void NiSkinPartition_dtor();};void Object::NiSkinPartition_dtor(){vtable=NiSkinPartition_vftable;Element* data=keys;if(data){Header* header=reinterpret_cast<Header*>(data)-1;int count=header->count;Element* end=data+count;for(--count;count>=0;--count)(--end)->NiSkinPartition_Partition_dtor();if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(header,false);}vtable=NiRefObject_vftable;_InterlockedDecrement(&NiRefObject_ms_uiObjects);}
}   // namespace ns_NiSkinPartition_dtor

// @f4 0x141bcbb20
namespace ns_NiSkinPartition_ReplacePartitions {
// The game's shared allocator state and scrap heap.  src: modding community
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, uint32_t flags);
extern "C" void NiSkinPartition_Partition_dtor(void* element);

// One element of the managed array; only its stride is known here.  src: 0x58-byte stride in the destructor loop
struct Element {
    uint8_t bytes[0x58];
};

// A heap block holding a counted array: the count precedes the elements.  src: RTTI (BSTArray)
struct ArrayBlock {
    int32_t count;   // 0x00
    uint32_t pad;    // 0x04
    Element items[1]; // 0x08
};

// Owner of the counted array, kept as a pointer and a cached count.  src: reasoned name (layout from the stores)
struct Owner {
    uint64_t pad00[2]; // 0x00
    int32_t count;     // 0x10
    uint32_t pad14;    // 0x14
    Element* data;     // 0x18
};

void NiSkinPartition_ReplacePartitions(Owner* self, Element* data, int32_t count)
{
    if (self->data != NULL) {
        ArrayBlock* block = (ArrayBlock*)((char*)self->data - 8);
        int32_t n = block->count;
        Element* end = self->data + n;
        while (--n >= 0) {
            NiSkinPartition_Partition_dtor(--end);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
    }
    self->count = count;
    self->data = data;
}
}   // namespace ns_NiSkinPartition_ReplacePartitions

// @f4 0x141bcbc30
namespace ns_NiSkinPartition_GetLevelActive {
struct NiRTTI;

namespace BSGraphics { class TriShape; }
class NiSkinPartition : public NiObject {
public:
    struct Partition {
        BSGraphics::TriShape* shape;
        uint64_t vertexDesc;
        NiObject* skinData;
        uint16_t* bones;
        float* weights;
        uint16_t* vertexMap;
        uint8_t* bonePalette;
        uint16_t* triangles;
        uint16_t* stripLengths;
        uint16_t numVertices, numTriangles, numBones, numStrips, bonesPerVertex;
        uint8_t lodLevel;
        bool globalVB;
    };

    unsigned int numPartitions;
    Partition* partitions;
    bool GetLevelActive(unsigned int mode, unsigned int level);
};

extern "C" const bool NiSkinPartition_Partition_bPartitionActiveTableS[2][4][3];

// src: PC_PDB_2019 0x141bcbc30
bool NiSkinPartition::GetLevelActive(unsigned int mode, unsigned int level)
{
    bool active = false;
    for (unsigned int i = 0; i < numPartitions; ++i) {
        const Partition& partition = partitions[i];
        if (NiSkinPartition_Partition_bPartitionActiveTableS[mode][level][partition.lodLevel]) {
            active = true;
            break;
        }
    }
    return active;
}
}   // namespace ns_NiSkinPartition_GetLevelActive

// @f4 0x141bcbc90
namespace ns_NiSkinPartition_BoneSet_Contains {
struct SortedIndexArray {
    const uint16_t* entries;
    uint32_t capacity;
    uint32_t size;

    bool NiSkinPartition_BoneSet_Contains(const SortedIndexArray& required) const;
};

bool SortedIndexArray::NiSkinPartition_BoneSet_Contains(const SortedIndexArray& required) const
{
    uint32_t index = 0;
    for (uint32_t needed = 0; needed < required.size; ++needed) {
        while (index < size && entries[index] < required.entries[needed]) {
            ++index;
        }
        if (index == size || entries[index] != required.entries[needed]) {
            return false;
        }
        ++index;
    }
    return true;
}
}   // namespace ns_NiSkinPartition_BoneSet_Contains

// @f4 0x141bcbd30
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
    unsigned int mergedSize = 0;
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
        ++mergedSize;
    }

    return mergedSize;
}
}   // namespace ns_NiSkinPartition_BoneSet_MergedSize

// @f4 0x141bcbde0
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
            return index < count ? bones[index] : 0xffff;
        }

        unsigned short* bones;
        unsigned int capacity;
        unsigned int count;
    };
};

// src: PC_PDB_2019 0x141bcbde0
void NiSkinPartition::BoneSet::Merge(const BoneSet& other)
{
    const unsigned short end = 0xffff;
    // An empty set stores the end marker at its first slot.
    unsigned short leftBone = bones[0];
    unsigned int rightBone = other.bones[0];
    unsigned int right = 0;
    unsigned int left = 0;
    unsigned int mergedCount = 0;
    const unsigned int mergedCapacity = count + other.count;
    unsigned short* merged = static_cast<unsigned short*>(NiMalloc(mergedCapacity * sizeof(unsigned short)));

    while (leftBone != end || static_cast<unsigned short>(rightBone) != end) {
        unsigned short bone;
        if (static_cast<unsigned short>(rightBone) < leftBone) {
            bone = static_cast<unsigned short>(rightBone);
            rightBone = other.GetBone(++right);
        } else {
            bone = leftBone;
            if (static_cast<unsigned short>(rightBone) == leftBone)
                rightBone = other.GetBone(++right);
            leftBone = static_cast<unsigned short>(GetBone(++left));
        }
        merged[mergedCount++] = bone;
    }

    NiFree(bones);
    capacity = mergedCapacity;
    bones = merged;
    count = mergedCount;
}
}   // namespace ns_NiSkinPartition_BoneSet_Merge

// @f4 0x141bcbf00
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
struct Group {
    void* entries;     // +0x00
    char pad08[4];
    uint32_t count;    // +0x0c
};

// The lookup state.  src: reasoned name
struct Lookup {
    void* values;      // +0x00
    char pad08[4];
    uint32_t count;    // +0x0c
};

extern "C" __declspec(dllimport) void* __cdecl bsearch(const void* key, const void* base, size_t count,
                                            size_t width, int (__cdecl* compare)(const void*, const void*));

// Tells whether every key of the three groups is present in the value table.
// src: reasoned name
bool NiSkinPartition_BoneSet_ContainsTriangle(Lookup* self, const uint16_t* keys, const Group* groups)
{
    for (uint32_t i = 0; i < 3; ++i) {
        const Group* group = &groups[keys[i]];
        uint32_t count = group->count;

        uint32_t j = 0;
        if (count != 0) {
            uint64_t offset = 0;
            do {
                uint16_t key = *(const uint16_t*)((const char*)group->entries + offset);
                if (bsearch(&key, self->values, self->count, 2,
                            (int (__cdecl*)(const void*, const void*))(void*)NiSkinPartition_BoneSet_CompareBones) == NULL)
                    return false;
                ++j;
                offset += 8;
            } while (j < count);
        }
    }

    return true;
}
}   // namespace ns_NiSkinPartition_BoneSet_ContainsTriangle

// @f4 0x141bcbfd0
namespace ns_NiSkinPartition_BoneSet_ContainsVertex {
int __cdecl NiSkinPartition_BoneSet_CompareBones(const void* a, const void* b);

struct Entry
{
    uint16_t id;
    char pad[6];
};

struct IdArray
{
    uint16_t* data;             // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
};

struct EntryArray
{
    Entry* data;      // 0x00
    char pad08[4];
    uint32_t size;              // 0x0c
};

bool NiSkinPartition_BoneSet_ContainsVertex(IdArray* sorted, EntryArray* entries)
{
    uint32_t count = entries->size;
    uint32_t i = 0;
    if (count)
    {
        uint64_t offset = i;
        do
        {
            uint16_t key = *(uint16_t*)((char*)entries->data + offset);
            if (!bsearch(&key, sorted->data, sorted->size, sizeof(uint16_t), NiSkinPartition_BoneSet_CompareBones))
                return false;
            ++i;
            offset += sizeof(Entry);
        } while (i < count);
    }
    return true;
}
}   // namespace ns_NiSkinPartition_BoneSet_ContainsVertex

// @f4 0x141bcc080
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


int NiSkinPartition_BoneSet_CompareBones(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m0 < apArg2->m0)
    {
        return -1;
    }
    return (apArg1->m0 > apArg2->m0);
}
}   // namespace ns_NiSkinPartition_BoneSet_CompareBones

// @f4 0x141bcc150
namespace ns_NiSkinPartition_VertexInteractions_Unitize {
struct WeightEntry {
    uint8_t unk00[4];
    float weight;
};

struct WeightList {
    WeightEntry* entries;
    uint8_t unk08[4];
    uint32_t count;
};

void NiSkinPartition_VertexInteractions_Unitize(WeightList* list)
{
    float total = 0.0f;
    uint32_t i = 0;
    for (; i < list->count; ++i)
        total += list->entries[i].weight;

    float scale = 1.0f / total;

    for (uint32_t j = 0; j < list->count; ++j)
        list->entries[j].weight *= scale;
}
}   // namespace ns_NiSkinPartition_VertexInteractions_Unitize

// @f4 0x141bcc3b0
namespace ns_NiSkinPartition_TriangleSet_AddTriangles {
struct U16Array
{
    uint16_t* data;
    uint32_t capacity;
    uint32_t size;

    void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(uint32_t newCapacity);
};

void NiSkinPartition_TriangleSet_AddTriangles(U16Array* self, uint32_t value, const uint32_t* values, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        if (values[i] == value)
        {
            if (self->size == self->capacity)
            {
                uint32_t newCapacity = self->capacity ? self->capacity * 2 : 1;
                self->NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(newCapacity);
            }
            self->data[self->size] = (uint16_t)i;
            ++self->size;
        }
    }
}
}   // namespace ns_NiSkinPartition_TriangleSet_AddTriangles

// @f4 0x141bcc450
namespace ns_NiStreamLoadBinary_unsigned_char_uint {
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

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint8_t>(NiStream& stream, uint8_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_char_uint

// @f4 0x141bcc480
namespace ns_NiStreamSaveBinary_unsigned_char_uint {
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

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint8_t>(NiStream& stream, uint8_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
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

struct ResourceEntry
{
    std::aligned_storage<0x58, 8>::type entryState;

    void* NiSkinPartition_Partition_vector_deleting_dtor(unsigned deletionFlags);
};

void NiSkinPartition_Partition_dtor(ResourceEntry* entry);

struct ArrayAllocation
{
    int32_t count;
    uint32_t reserved;
};

void* ResourceEntry::NiSkinPartition_Partition_vector_deleting_dtor(unsigned deletionFlags)
{
    const unsigned freeStorage = 1;
    const unsigned destroyArray = 2;
    if (deletionFlags & destroyArray)
    {
        ArrayAllocation* allocation = reinterpret_cast<ArrayAllocation*>(this) - 1;
        int32_t remaining = allocation->count;
        ResourceEntry* end = this + remaining;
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
namespace ns_NiSkinPartition_scalar_deleting_dtor {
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
}   // namespace ns_NiSkinPartition_scalar_deleting_dtor

// @f4 0x141bcc610
namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Add {
struct U16Array
{
    uint16_t* data;
    uint32_t capacity;
    uint32_t size;

    void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(uint32_t newCapacity);
    void Push(const uint16_t* value);
};

void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Add(U16Array* self, const uint16_t* value)
{
    if (self->size == self->capacity)
    {
        uint32_t newCapacity = self->capacity ? self->capacity * 2 : 1;
        self->NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(newCapacity);
    }
    self->data[self->size] = *value;
    ++self->size;
}
}   // namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Add

// @f4 0x141bcc6f0
namespace ns_NiSkinPartition_GetRTTI {
struct NiRTTI;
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

// @f4 0x141bcc700
namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_GetSize {
struct Object
{
    uint8_t unk00[0xC];
    uint32_t value; // 0x0C
};

// Returns the 32-bit field at offset 0xC.
uint32_t NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_GetSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_GetSize

// @f4 0x141bcc710
namespace ns_NiTSet_GetSize_NiSkinPartition {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
int NiTSet_GetSize_NiSkinPartition(const UnknownRecord* record)
{
    return record->unk0c;
}
}   // namespace ns_NiTSet_GetSize_NiSkinPartition

// @f4 0x141bcc720
namespace ns_NiTSet_OrderedRemoveAt {
struct PtrArray
{
    void** data;
    uint32_t unk08;
    uint32_t size;
};

void NiTSet_OrderedRemoveAt(PtrArray* array, uint32_t index)
{
    uint32_t count = array->size - 1;
    while (index < count)
    {
        void** data = array->data;
        uint32_t next = index + 1;
        data[index] = data[next];
        index = next;
        count = array->size - 1;
    }
    --array->size;
}
}   // namespace ns_NiTSet_OrderedRemoveAt

// @f4 0x141bcc760
namespace ns_NiSkinPartition_Partition_QGlobalVB {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint16_t unk50;
    uint8_t unk52;
    uint8_t unk53;
};

unsigned int NiSkinPartition_Partition_QGlobalVB(UnkObject* self) {
    return self->unk53;
}
}   // namespace ns_NiSkinPartition_Partition_QGlobalVB

// @f4 0x141bcc770
namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct Cls {
    uint16_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" void NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc(Cls* self, uint32_t count)
{
    if (count == self->unk08) {
        return;
    }
    uint16_t* rdi;
    uint32_t r9d;
    if (count != 0) {
        rdi = static_cast<uint16_t*>(NiMalloc_uint64(static_cast<uint64_t>(count) * 2));
        r9d = 0;
        if (self->unk0c > 0) {
            do {
                uint32_t idx = r9d;
                ++r9d;
                rdi[idx] = self->data[idx];
            } while (r9d < self->unk0c);
        }
    } else {
        r9d = 0;
        rdi = nullptr;
    }
    NiFree_NiMemoryDefines(self->data);
    self->data = rdi;
    self->unk08 = count;
}
}   // namespace ns_NiTSet_unsigned_short_NiTMallocInterface_unsigned_short_Realloc

// @f4 0x142aefbd0
namespace ns_init_NiSkinPartition_ms_RTTI {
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
}   // namespace ns_init_NiSkinPartition_ms_RTTI
