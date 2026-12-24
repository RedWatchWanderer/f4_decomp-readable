// Functions of gamebryo/corelibs/nimain/NiTriStripsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141bd65a0
namespace ns_NiTriStripsData_LoadBinary {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiStream;
class NiTriBasedGeomData;
extern void NiTriBasedGeomData_LoadBinary(NiTriBasedGeomData *self, class NiStream & kStream);
extern void * NiMalloc_u_int64(unsigned __int64 stSizeInBytes);
template<class T>
inline void NiStreamLoadBinary(NiStream& stream, T* values, unsigned count) {
    stream.m_pkIstr->Read(values, count * sizeof(T));
}
class NiObjectGroup {
    char allocationState[0x10];
    char* next;
    unsigned allocations;
public:
    void* Allocate(unsigned bytes) {
        char* start = next;
        next += bytes;
        ++allocations;
        return start;
    }
};
class NiTriBasedGeomData {
protected:
    struct Methods {
        void (*geometryMethods[37])();
        NiObjectGroup* (*GetGroup)(NiTriBasedGeomData*);
    } *methods;
    char geometryState[0x68];
    unsigned short m_usTriangles;
    char triangleState[14];
    NiObjectGroup* GetGroup() { return methods->GetGroup(this); }
};
class NiTriStripsData : public NiTriBasedGeomData {
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141bd65a0
void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData_LoadBinary(this, kStream);
    kStream.Read(m_usStrips);
    if (m_usStrips > 0) {
        if (GetGroup()) {
            unsigned bytes = m_usStrips * sizeof(unsigned short);
            m_pusStripLengths = static_cast<unsigned short*>(GetGroup()->Allocate(bytes));
        } else
            m_pusStripLengths = static_cast<unsigned short*>(NiMalloc_u_int64(m_usStrips * sizeof(unsigned short)));
        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);
        bool bHasList;
        kStream.Read(bHasList);
        if (bHasList) {
            unsigned count = static_cast<unsigned short>(m_usTriangles + 2 * m_usStrips);
            if (GetGroup())
                m_pusStripLists = static_cast<unsigned short*>(GetGroup()->Allocate(count * sizeof(unsigned short)));
            else
                m_pusStripLists = static_cast<unsigned short*>(NiMalloc_u_int64(count * sizeof(unsigned short)));
            kStream.m_pkIstr->Read(m_pusStripLists, count * sizeof(unsigned short));
        }
    }
}
}   // namespace ns_NiTriStripsData_LoadBinary

// @f4 0x141bd6720
namespace ns_NiTriStripsData_LinkObject {
void NiTriBasedGeomData_LinkObject();

void NiTriStripsData_LinkObject(void)
{
    NiTriBasedGeomData_LinkObject();
    return;
}
}   // namespace ns_NiTriStripsData_LinkObject

// @f4 0x141bd6730
namespace ns_NiTriStripsData_RegisterStreamables {
void NiTriBasedGeomData_RegisterStreamables();

void NiTriStripsData_RegisterStreamables(void)
{
    NiTriBasedGeomData_RegisterStreamables();
    return;
}
}   // namespace ns_NiTriStripsData_RegisterStreamables

// @f4 0x141bd6740
namespace ns_NiTriStripsData_SaveBinary {
class NiBinaryStream {
    size_t absoluteCurrentPos;

public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    void Write(const void* buffer, size_t size)
    {
        absoluteCurrentPos += DoWrite(buffer, size);
    }

protected:
    virtual size_t DoRead(void* buffer, size_t size) = 0;
    virtual size_t DoWrite(const void* buffer, size_t size) = 0;
};

class NiStream {
    unsigned char objectStreamState[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;

public:
    template <class T> void Save(const T* elements, unsigned count = 1)
    {
        output->Write(elements, count * static_cast<unsigned>(sizeof(T)));
    }
};

class NiGeometryData {
public:
    virtual void SaveBinary(NiStream& stream);

private:
    unsigned char geometryState[0x68];
};

class NiTriBasedGeomData : public NiGeometryData {
public:
    void SaveBinary(NiStream& stream) override;

protected:
    unsigned short triangleCount;

private:
    unsigned char triangleState[0xe];
};

class NiTriStripsData : public NiTriBasedGeomData {
public:
    void SaveBinary(NiStream& stream) override;

private:
    unsigned short stripCount;
    unsigned short* stripLengths;
    unsigned short* stripIndices;
};

// src: PC_PDB_2019 0x141bd6740
void NiTriStripsData::SaveBinary(NiStream& stream)
{
    NiTriBasedGeomData::SaveBinary(stream);
    stream.Save(&stripCount);
    if (stripCount) {
        stream.Save(stripLengths, stripCount);
        bool hasIndices = stripIndices != nullptr;
        stream.Save(&hasIndices);
        if (hasIndices) {
            unsigned short indexCount = static_cast<unsigned short>(triangleCount + 2 * stripCount);
            stream.Save(stripIndices, indexCount);
        }
    }
}
}   // namespace ns_NiTriStripsData_SaveBinary

// @f4 0x141bd6840
namespace ns_NiTriStripsData_IsEqual {
// src: RTTI (class name)
class NiTriStripsData;
bool NiTriBasedGeomData_IsEqual(NiTriStripsData* self, NiTriStripsData* other);

// src: RTTI (class name; this is its virtual function slot 31)
class NiTriStripsData {
public:
    uint8_t unk00[0x70];
    uint16_t unk70;
    uint8_t unk72[0xe];
    uint16_t stripCount;    // 0x80
    uint16_t unk82;
    uint32_t unk84;
    uint16_t* stripLengths; // 0x88
    uint16_t* points;       // 0x90

    bool IsEqual(NiTriStripsData* other);
};

bool NiTriStripsData::IsEqual(NiTriStripsData* other)
{
    if (!NiTriBasedGeomData_IsEqual(this, other))
        return false;
    if (stripCount != other->stripCount)
        return false;
    for (uint32_t i = 0; i < stripCount; ++i) {
        if (stripLengths[i] != other->stripLengths[i])
            return false;
    }
    uint16_t total = stripCount + stripCount + unk70;
    uint32_t pointCount = total;
    for (uint32_t i = 0; i < pointCount; ++i) {
        if (points[i] != other->points[i])
            return false;
    }
    return true;
}
}   // namespace ns_NiTriStripsData_IsEqual

// @f4 0x141bd69e0
namespace ns_NiTriStripsData_ctor_NiTriStripsData {
extern const void* const NiTriStripsData_vftable[];

class NiPoint3;
class NiColorA;
class NiPoint2;

namespace NiGeometryData
{
    template <class T>
    class TPtrAllocation
    {
    public:
        T* m_pData;
    };

    enum DataFlags : unsigned int
    {
        DATA_FLAG_NONE = 0
    };
}

using NiGeometryData::DataFlags;

struct NiTriBasedGeomData
{
    unsigned char m_data[128];

protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                       NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short a6, DataFlags eNBTMethod, unsigned short usTriangles);
};

struct NiTriStripsData : NiTriBasedGeomData
{
    unsigned short m_usStrips;
    unsigned short m_pad;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;

    NiTriStripsData(unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd69e0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                                 unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
                         (unsigned short)(pkTexture.m_pData != 0), eNBTMethod, usTriangles)
{
    *(const void**)this = NiTriStripsData_vftable;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData

// @f4 0x141bd6a80
namespace ns_NiTriStripsData_ctor_NiTriStripsData_2 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiColorA> pkColor,
                    TPtrAllocation<NiPoint2> pkTexture,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6a80
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiColorA> pkColor,
                                 TPtrAllocation<NiPoint2> pkTexture,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_2

// @f4 0x141bd6b10
namespace ns_NiTriStripsData_ctor_NiTriStripsData_3 {
struct NiPoint2;
struct NiPoint3;
struct NiColorA;

namespace NiGeometryData
{
    enum DataFlags : uint32_t
    {
        DATA_FLAGS_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        T* m_ptr;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
}

struct NiTriBasedGeomData
{
    void* vtable;
    uint8_t pad08[0x78];
};

void NiTriBasedGeomData_ctor_NiTriBasedGeomData(NiTriBasedGeomData* data, uint16_t vertices,
                   NiGeometryData::TPtrAllocation<NiPoint3> vertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> normal,
                   NiGeometryData::TPtrAllocation<NiColorA> color,
                   NiGeometryData::TPtrAllocation<NiPoint2> texture,
                   uint16_t uvSets, NiGeometryData::DataFlags flags, uint16_t triangles);

extern unsigned char NiTriStripsData_vftable[];

struct NiTriStripsData : NiTriBasedGeomData
{
    uint16_t m_usStrips;
    uint8_t pad82[6];
    uint16_t* m_pusStripLengths;
    uint16_t* m_pusStripLists;

    NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                    uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists);
};

// src: PC_PDB_2019 0x141bd6b10
NiTriStripsData::NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                                 uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists)
{
    NiTriBasedGeomData* base = this;
    NiGeometryData::TPtrAllocation<NiColorA> color;
    color.m_ptr = nullptr;
    uint16_t uvSets = pkTexture.m_ptr != nullptr ? 1 : 0;

    NiTriBasedGeomData_ctor_NiTriBasedGeomData(base, usVertices, pkVertex, pkNormal, color, pkTexture, uvSets, eNBTMethod, usTriangles);

    vtable = NiTriStripsData_vftable;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_3

// @f4 0x141bd6bb0
namespace ns_NiTriStripsData_ctor_NiTriStripsData_4 {
// src: PC_PDB_2019 0x141bd6bb0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), NiGeometryData::TPtrAllocation<NiColorA>(), pkTexture, (unsigned short)(pkTexture.m_pkData != 0), NiGeometryData::NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_4

// @f4 0x141bd6c40
namespace ns_NiTriStripsData_ctor_NiTriStripsData_5 {
// src: PC_PDB_2019 0x141bd6c40
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_5

// @f4 0x141bd6cd0
namespace ns_NiTriStripsData_ctor_NiTriStripsData_6 {
// src: PC_PDB_2019 0x141bd6cd0
class NiPoint2; class NiPoint3; class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList);
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, usTriangles)
{ m_usStrips = usStrips; m_pusStripLengths = pusStripLengths; m_pusStripLists = pusStripLists; }
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_6

// @f4 0x141bd6d50
namespace ns_NiTriStripsData_ctor_NiTriStripsData_7 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiPoint3> pkNormal,
                    DataFlags eNBTMethod,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6d50
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiPoint3> pkNormal,
                                 DataFlags eNBTMethod,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, 0, 0, 0, eNBTMethod, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_7

// @f4 0x141bd6de0
namespace ns_NiTriStripsData_ctor_NiTriStripsData_8 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6de0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, 0, 0, 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiTriStripsData_8

// @f4 0x141bd6e60
namespace ns_NiTriStripsData_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned short u80;
	char pad82[0x6];
	unsigned __int64 u88;
	unsigned __int64 u90;
};
extern void* NiTriStripsData_vftable[];
void NiTriBasedGeomData_ctor_void(Object* apThis);

Object* NiTriStripsData_ctor_void(Object* apThis)
{
	NiTriBasedGeomData_ctor_void(apThis);
	apThis->pVtable = NiTriStripsData_vftable;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace ns_NiTriStripsData_ctor_void

// @f4 0x141bd6fa0
namespace ns_NiTriStripsData_GetTriangleIndices {
// src: RTTI (.?AVNiTriStripsData@@); fields from this function, names from the modding community (Gamebryo)
class NiTriStripsData {
public:
    virtual ~NiTriStripsData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint16_t* stripLengths;  // 88
    uint16_t* stripLists;    // 90
};

// src: modding community (NiTriBasedGeomData::GetTriangleIndices, overridden by NiTriStripsData) and RTTI. Finds the
// strip that holds triangle index and returns its three vertex indices, swapping the first two on odd triangles so
// every triangle keeps the same winding.
void GetTriangleIndices(NiTriStripsData* data, uint16_t index, uint16_t& i0, uint16_t& i1, uint16_t& i2)
{
    uint16_t* strip = data->stripLists;
    uint16_t triangles;
    uint16_t j = 0;
    while (index >= (triangles = data->stripLengths[j] - 2)) {
        index -= triangles;
        strip += data->stripLengths[j++];
    }
    if (index & 1) {
        i0 = strip[index + 1];
        i1 = strip[index];
    } else {
        i0 = strip[index];
        i1 = strip[index + 1];
    }
    i2 = strip[index + 2];
}
}   // namespace ns_NiTriStripsData_GetTriangleIndices

// @f4 0x141bd7040
namespace ns_NiTriStripsData_SetData {
typedef uint64_t (*StoredCallback1)();
typedef void (*StoredCallback2)(uint64_t, uint64_t);

void NiTriStripsData_SetData(int64_t *argument1,uint16_t argument2,int64_t argument3,int64_t argument4)

{

  int64_t value1;

  value1 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x128)))();

  if (value1 != 0) {

    (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x130)))((uint64_t)(argument1), (uint64_t)(0));

  }

  *(uint16_t *)(argument1 + 0x10) = argument2;

  argument1[0x11] = argument3;

  argument1[0x12] = argument4;

  return;

}
}   // namespace ns_NiTriStripsData_SetData

// @f4 0x141bd70b0
namespace ns_NiTriStripsData_Replace {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void NiFree(void* pMemory);

class NiObjectGroup
{
public:
    ~NiObjectGroup();

    uint32_t m_uiSize;       // 0x00, set by the constructor (guess name)
    void*    m_pvBuffer;     // 0x08, NiMalloc'd, freed by the destructor (guess name)
    void*    m_pvFree;       // 0x10 (guess name)
    uint32_t m_uiRefCount;   // 0x18

    // Inline in the source (no out-of-line copy); delete expands to dtor + Deallocate.

    void DecRefCount()
    {
        if (--m_uiRefCount == 0)
        {
            this->~NiObjectGroup();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

// Virtual slots before the group accessor are placeholders; GetGroup (slot 0x128) is a reasoned name.
class NiTriStripsData
{
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual NiObjectGroup* GetGroup();   // slot 0x128

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint16_t m_usTriangles;              // 0x70, NiTriBasedGeomData triangle count
    uint16_t usUnknown72;                // meaning unknown
    uint32_t uiUnknown74;                // meaning unknown
    uint64_t uiUnknown78;                // meaning unknown
    uint16_t m_usStrips;                 // 0x80
    uint16_t usUnknown82;                // meaning unknown
    uint32_t uiUnknown84;                // meaning unknown
    uint16_t* m_pusStripLengths;         // 0x88
    uint16_t* m_pusStripLists;           // 0x90

    void Replace(unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd70b0
void NiTriStripsData::Replace(unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (GetGroup())
    {
        if (pusStripLengths != m_pusStripLengths)
            GetGroup()->DecRefCount();
        if (pusStripLists != m_pusStripLists)
            GetGroup()->DecRefCount();
    }
    else
    {
        if (pusStripLengths != m_pusStripLengths)
            NiFree(m_pusStripLengths);
        if (pusStripLists != m_pusStripLists)
            NiFree(m_pusStripLists);
    }

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;

    m_usTriangles = 0;
    for (unsigned short i = 0; i < usStrips; i++)
        m_usTriangles += pusStripLengths[i] - 2;
}
}   // namespace ns_NiTriStripsData_Replace

// @f4 0x141bd7220
namespace ns_NiTriStripsData_GetStripData {
extern "C" void NiTriStripsData_GetStripData(void* self, uint16_t* out0, uint64_t* out1, uint64_t* out2, uint32_t* out3)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *out0 = *reinterpret_cast<uint16_t*>(p + 0x80);
    *out1 = *reinterpret_cast<uint64_t*>(p + 0x88);
    *out2 = *reinterpret_cast<uint64_t*>(p + 0x90);
    uint16_t a = *reinterpret_cast<uint16_t*>(p + 0x70);
    uint16_t b = *reinterpret_cast<uint16_t*>(p + 0x80);
    *out3 = static_cast<uint32_t>(static_cast<uint16_t>(a + b + b));
}
}   // namespace ns_NiTriStripsData_GetStripData

// @f4 0x141bd7260
namespace ns_NiTriStripsData_GetBlockAllocationSize {
// Returns the base strip index.  src: traced callee
extern "C" int NiObject_GetBlockAllocationSize(void* self);

// The strip data object.  src: RTTI (NiTriStripsData)
struct NiTriStripsData {
    uint8_t m_pad00[0x70];
    uint16_t m_uField70;   // +0x70
    uint8_t m_pad72[0x0e];
    uint16_t m_uField80;   // +0x80
};

// Returns the total index count.
// src: RTTI (NiTriStripsData, virtual function slot 36)
int NiTriStripsData_GetBlockAllocationSize(NiTriStripsData* self)
{
    uint16_t& uField80 = self->m_uField80;
    uint16_t uSum = (uint16_t)(uField80 + uField80 + self->m_uField70);
    uint32_t uCount = (uint32_t)(uSum + uField80) * 2;

    return NiObject_GetBlockAllocationSize(self) + uCount;
}
}   // namespace ns_NiTriStripsData_GetBlockAllocationSize

// @f4 0x141bd72b0
namespace ns_NiObjectGroup_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiObjectGroup_dtor(void*, int);

void* NiObjectGroup_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiObjectGroup_dtor(apArg1, apArg2);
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
}   // namespace ns_NiObjectGroup_scalar_deleting_dtor

// @f4 0x141bd7310
namespace ns_NiTriStripsData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiTriStripsData;

void NiTriStripsData_dtor(NiTriStripsData* object);  // NiTriStripsData's destructor

// src: RTTI (slot 0 of NiTriStripsData's vtable, .?AVNiTriStripsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTriStripsData* object, unsigned int flags)
{
    NiTriStripsData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTriStripsData_scalar_deleting_dtor

// @f4 0x141bd73a0
namespace ns_NiObjectGroup_DecRefCount {
extern "C" void NiObjectGroup_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x18];
    int32_t refCount;
};

extern "C" void NiObjectGroup_DecRefCount(Cls* self)
{
    if (--self->refCount != 0) {
        return;
    }
    NiObjectGroup_dtor(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
}
}   // namespace ns_NiObjectGroup_DecRefCount

// @f4 0x141bd73f0
namespace ns_NiTriStripsData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTriStripsData_ms_RTTI;

class NiTriStripsData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriStripsData::GetRTTI() const
{
    return &NiTriStripsData_ms_RTTI;
}
}   // namespace ns_NiTriStripsData_GetRTTI

// @f4 0x141bd7400
namespace ns_NiTriStripsData_GetStripLengthSum {
struct Object {
    char unk00[0x70];
    unsigned short base;    // 70
    char unk72[0xe];
    unsigned short pairs;   // 80
};

// src: reasoned; the base count plus two per pair. Name unknown.
int NiTriStripsData_GetStripLengthSum(const Object* object)
{
    return object->base + object->pairs * 2;
}
}   // namespace ns_NiTriStripsData_GetStripLengthSum

// @f4 0x141bd7410
namespace ns_NiTriStripsData_IsTriStripsData {
class NiTriStripsData;

NiTriStripsData* NiTriStripsData_IsTriStripsData(NiTriStripsData* self)
{
    return self;
}
}   // namespace ns_NiTriStripsData_IsTriStripsData

// @f4 0x142af0190
namespace ns_init_NiTriStripsData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriStripsData_ms_RTTI;
extern TypeInfo NiTriBasedGeomData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStripsData type by name.  src: STRING "NiTriStripsData"
void init_NiTriStripsData_ms_RTTI()
{
    NiRTTI_ctor(&NiTriStripsData_ms_RTTI, "NiTriStripsData", &NiTriBasedGeomData_ms_RTTI);
}
}   // namespace ns_init_NiTriStripsData_ms_RTTI
