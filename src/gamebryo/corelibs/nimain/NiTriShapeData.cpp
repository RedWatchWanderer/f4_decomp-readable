// Functions of gamebryo/corelibs/nimain/NiTriShapeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <new>
#include <intrin.h>
#include <stddef.h>

// @f4 0x141bd5be0
namespace ns_NiTriShapeData_LoadBinary {
class NiStream;

struct NiReader
{
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Advance(uint64_t size);  // vtable +0x10
    virtual void Dummy3();
    virtual void Dummy4();
    virtual uint64_t Read(void* buffer, uint64_t size);  // vtable +0x28

    uint64_t position;  // 8
};

class NiStream
{
public:
    char pad00[0x398];
    NiReader* reader;  // 398
};

class NiTriBasedGeomData
{
public:
    virtual ~NiTriBasedGeomData();
    virtual void LoadBinary(NiStream& stream);
};

extern "C" void* NiMalloc_u_int64(uint64_t size);

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    // src: PC_PDB_2019 0x141bd5be0
    void LoadBinary(NiStream& stream);

    char pad08[0x80 - 0x08];
    uint32_t vertexCount;  // 80
    void* vertices;  // 88
};

void NiTriShapeData::LoadBinary(NiStream& stream)
{
    NiTriBasedGeomData::LoadBinary(stream);

    NiReader* reader = stream.reader;
    reader->position += reader->Read(&vertexCount, 4);

    uint8_t hasVertices;
    reader = stream.reader;
    reader->position += reader->Read(&hasVertices, 1);

    if (hasVertices && vertexCount)
    {
        void* buffer = NiMalloc_u_int64((uint64_t)vertexCount * 2);
        vertices = buffer;
        reader = stream.reader;
        reader->position += reader->Read(buffer, (uint64_t)vertexCount * 2);
    }

    uint16_t num;
    reader = stream.reader;
    reader->position += reader->Read(&num, 2);

    if (num)
    {
        for (uint16_t i = 0; i < num; ++i)
        {
            NiReader* r = stream.reader;
            uint16_t value;
            r->position += r->Read(&value, 2);
            if (value)
            {
                NiReader* r2 = stream.reader;
                uint64_t size = (uint64_t)value * 2;
                r2->Advance(size);
            }
        }
    }
}
}   // namespace ns_NiTriShapeData_LoadBinary

// @f4 0x141bd5d10
namespace ns_NiTriShapeData_LinkObject {
void NiTriBasedGeomData_LinkObject();

void NiTriShapeData_LinkObject(void)
{
    NiTriBasedGeomData_LinkObject();
    return;
}
}   // namespace ns_NiTriShapeData_LinkObject

// @f4 0x141bd5d20
namespace ns_NiTriShapeData_RegisterStreamables {
void NiTriBasedGeomData_RegisterStreamables();

void NiTriShapeData_RegisterStreamables(void)
{
    NiTriBasedGeomData_RegisterStreamables();
    return;
}
}   // namespace ns_NiTriShapeData_RegisterStreamables

// @f4 0x141bd5d30
namespace ns_NiTriShapeData_SaveBinary {
struct BinaryOutput {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiStream {
public:
    uint8_t unknown00[0x3a0];
    BinaryOutput* output;
};

class NiTriBasedGeomData {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void SaveBinary(NiStream& kStream);
    uint8_t pad08[0x80 - 8];
};

class NiTriShapeData : public NiTriBasedGeomData {
public:
    virtual void SaveBinary(NiStream& kStream);

    uint32_t m_uiTriListLength;     // 0x80
    uint32_t pad84;
    uint16_t* m_pusTriList;         // 0x88
};

// src: PC_PDB_2019 0x141bd5d30
void NiTriShapeData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);
    kStream.output->Write(&m_uiTriListLength, 4);
    bool bHasList = m_pusTriList != 0;
    kStream.output->Write(&bHasList, 1);
    if (bHasList)
    {
        uint16_t* list = m_pusTriList;
        uint32_t len = m_uiTriListLength;
        kStream.output->Write(list, len * 2);
    }
    unsigned short usnormals = 0;
    kStream.output->Write(&usnormals, 2);
}
}   // namespace ns_NiTriShapeData_SaveBinary

// @f4 0x141bd5e00
namespace ns_NiTriShapeData_IsEqual {
extern "C" int memcmp(const void*, const void*, size_t);

class NiTriShapeData
{
public:
    bool IsEqual(NiTriShapeData* other);
    bool NiTriBasedGeomData_IsEqual(NiTriShapeData* other);

    char pad00[0x80];
    uint32_t triangleCount;     // 0x80
    uint16_t* triangles;        // 0x88
};

bool NiTriShapeData::IsEqual(NiTriShapeData* other)
{
    if (!NiTriBasedGeomData_IsEqual(other))
        return false;
    if (triangleCount != other->triangleCount)
        return false;
    return memcmp(triangles, other->triangles, triangleCount * 2) == 0;
}
}   // namespace ns_NiTriShapeData_IsEqual

// @f4 0x141bd5f40
namespace ns_NiTriShapeData_ctor_NiTriShapeData {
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

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiPoint3> pkNormal,
                   TPtrAllocation<NiColorA> pkColor,
                   TPtrAllocation<NiPoint2> pkTexture,
                   DataFlags eNBTMethod,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd5f40
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiPoint3> pkNormal,
                               TPtrAllocation<NiColorA> pkColor,
                               TPtrAllocation<NiPoint2> pkTexture,
                               DataFlags eNBTMethod,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, eNBTMethod,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData

// @f4 0x141bd5fd0
namespace ns_NiTriShapeData_ctor_NiTriShapeData_2 {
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

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiColorA> pkColor,
                   TPtrAllocation<NiPoint2> pkTexture,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd5fd0
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiColorA> pkColor,
                               TPtrAllocation<NiPoint2> pkTexture,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData_2

// @f4 0x141bd6060
namespace ns_NiTriShapeData_ctor_NiTriShapeData_3 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T> class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(T* pkData) : m_pkData(pkData) {}
        T* m_pkData;
    };

    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
        NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
        NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);

    virtual ~NiTriBasedGeomData();

    unsigned char m_baseData[120];
};

// src: PC_PDB_2019 0x141bd6060
class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
    NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, 0, pkTexture,
          pkTexture.m_pkData != 0, eNBTMethod, (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData_3

// @f4 0x141bd60f0
namespace ns_NiTriShapeData_ctor_NiTriShapeData_4 {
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

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices,
                   TPtrAllocation<NiPoint3> pkVertex,
                   TPtrAllocation<NiPoint2> pkTexture,
                   unsigned int auiTriangles,
                   unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd60f0
NiTriShapeData::NiTriShapeData(unsigned short usVertices,
                               TPtrAllocation<NiPoint3> pkVertex,
                               TPtrAllocation<NiPoint2> pkTexture,
                               unsigned int auiTriangles,
                               unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, 0, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE,
                         (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData_4

// @f4 0x141bd6170
namespace ns_NiTriShapeData_ctor_NiTriShapeData_5 {
class NiPoint3;
class NiPoint2;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags { NBT_METHOD_NONE = 0 };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation() { this->m_pkData = 0; }
    };

    virtual ~NiGeometryData();
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal,
        TPtrAllocation<NiColorA> pkColor, TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
        DataFlags eNBTMethod, unsigned short usTriangles);
    char m_pad[0x80 - 8];
};

class NiTriShapeData : public NiTriBasedGeomData
{
public:
    NiTriShapeData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex, TPtrAllocation<NiPoint3> pkNormal,
        TPtrAllocation<NiColorA> pkColor, DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    virtual ~NiTriShapeData();

    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};

// src: PC_PDB_2019 0x141bd6170
NiTriShapeData::NiTriShapeData(unsigned short usVertices, TPtrAllocation<NiPoint3> pkVertex,
    TPtrAllocation<NiPoint3> pkNormal, TPtrAllocation<NiColorA> pkColor, DataFlags eNBTMethod,
    unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, TPtrAllocation<NiPoint2>(), 0, eNBTMethod,
        (unsigned short)auiTriangles)
{
    m_uiTriListLength = 3 * auiTriangles;
    m_pusTriList = pusTriList;
}
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData_5

// @f4 0x141bd61f0
namespace ns_NiTriShapeData_ctor_NiTriShapeData_6 {
// src: PC_PDB_2019 0x141bd61f0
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
NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, auiTriangles)
{ m_uiTriListLength = auiTriangles * 3; m_pusTriList = pusTriList; }
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData_6

// @f4 0x141bd6260
namespace ns_NiTriShapeData_ctor_NiTriShapeData_7 {
// src: PC_PDB_2019 0x141bd6260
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
NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, NiGeometryData::TPtrAllocation<NiColorA>(), NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, auiTriangles)
{ m_uiTriListLength = auiTriangles * 3; m_pusTriList = pusTriList; }
}   // namespace ns_NiTriShapeData_ctor_NiTriShapeData_7

// @f4 0x141bd62e0
namespace ns_NiTriShapeData_ctor_u_short_NiGeometryData_TPtrAllocation_NiPoint3_u_int_u_short {
// src: PC_PDB_2019 0x141bd62e0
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
NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), NiGeometryData::TPtrAllocation<NiColorA>(), NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, auiTriangles)
{ m_uiTriListLength = auiTriangles * 3; m_pusTriList = pusTriList; }
}   // namespace ns_NiTriShapeData_ctor_u_short_NiGeometryData_TPtrAllocation_NiPoint3_u_int_u_short

// @f4 0x141bd6350
namespace ns_NiTriShapeData_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned int u80;
	char pad84[0x4];
	unsigned __int64 u88;
};
extern void* NiTriShapeData_vftable[];
void NiTriBasedGeomData_ctor_void(Object* apThis);

Object* NiTriShapeData_ctor_void(Object* apThis)
{
	NiTriBasedGeomData_ctor_void(apThis);
	apThis->pVtable = NiTriShapeData_vftable;
	apThis->u80 = 0;
	apThis->u88 = 0;
	return apThis;
}
}   // namespace ns_NiTriShapeData_ctor_void

// @f4 0x141bd6390
namespace ns_NiTriShapeData_dtor {
extern "C" void* NiTriShapeData_vftable;
extern "C" void NiFree_void(void* ptr);
extern "C" void NiTriBasedGeomData_dtor(void* self);

extern "C" void NiTriShapeData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &NiTriShapeData_vftable;
    void* ptr = *reinterpret_cast<void**>(p + 0x88);
    if (ptr != nullptr) {
        NiFree_void(ptr);
    }
    NiTriBasedGeomData_dtor(self);
}
}   // namespace ns_NiTriShapeData_dtor

// @f4 0x141bd63f0
namespace ns_NiTriShapeData_GetTriangleIndices {
struct NiTriShapeData {
    char unknown[0x88];
    const uint16_t* triangleIndices;

    void GetTriangleIndices(uint16_t index, uint16_t& first, uint16_t& second, uint16_t& third) const;
};

void NiTriShapeData::GetTriangleIndices(uint16_t index, uint16_t& first, uint16_t& second, uint16_t& third) const
{
    unsigned firstIndex = index * 3;
    const uint16_t* vertices = triangleIndices;
    unsigned secondIndex = firstIndex + 1;
    unsigned thirdIndex = secondIndex + 1;
    first = vertices[firstIndex];
    second = vertices[secondIndex];
    third = vertices[thirdIndex];
}
}   // namespace ns_NiTriShapeData_GetTriangleIndices

// @f4 0x141bd6430
namespace ns_NiTriShapeData_Replace {
void NiFree(void* pointer);

struct Object
{
    uint8_t unknown000[0x70];
    uint16_t unknown070;
    uint8_t unknown072[0xe];
    uint32_t unknown080;
    uint8_t unknown084[0x4];
    void* unknown088;
};

void NiTriShapeData_Replace(Object* object, uint32_t value, void* pointer)
{
    void* previous = (void*)_InterlockedExchange64((int64_t*)&object->unknown088, (int64_t)pointer);
    if (pointer != previous && previous != NULL)
        NiFree(previous);
    object->unknown070 = value;
    object->unknown080 = value * 3;
}
}   // namespace ns_NiTriShapeData_Replace

// @f4 0x141bd64a0
namespace ns_NiTriShapeData_GetStripData {
// src: RTTI NiTriShapeData, virtual function slot 48
class NiTriShapeData
{
public:
	void GetStripData(unsigned short& count, void** normals, void** triangles, unsigned int* indexCount);

	void* unk00;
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
	unsigned short triangleCount;   // 70
	unsigned short unk72;
	unsigned int unk74;
	void* unk78;
	void* unk80;
	void* triangleList;             // 88
};

void NiTriShapeData::GetStripData(unsigned short& count, void** normals, void** triangles, unsigned int* indexCount)
{
	count = triangleCount;
	*normals = 0;
	*triangles = triangleList;
	*indexCount = triangleCount * 3;
}
}   // namespace ns_NiTriShapeData_GetStripData

// @f4 0x141bd64d0
namespace ns_CreateNS_NiTriShapeData_Create {
void NiTriShapeData_CreateObject();

void CreateNS_NiTriShapeData_Create(void)
{
    NiTriShapeData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiTriShapeData_Create

// @f4 0x141bd64e0
namespace ns_NiTriShapeData_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTriShapeData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_void(void*, int);
void* NiTriBasedGeomData_dtor(void*);

void* NiTriShapeData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = NiTriShapeData_vftable;
    if (apArg1->m88 != 0)
    {
        NiFree_void(apArg1->m88, apArg2);
    }
    NiTriBasedGeomData_dtor(apArg1);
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
}   // namespace ns_NiTriShapeData_scalar_deleting_dtor

// @f4 0x141bd6560
namespace ns_NiTriBasedGeomData_GetActiveTriangleCount {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint16_t unk70;
};

unsigned int NiTriBasedGeomData_GetActiveTriangleCount(UnkObject* self) {
    return self->unk70;
}
}   // namespace ns_NiTriBasedGeomData_GetActiveTriangleCount

// @f4 0x141bd6570
namespace ns_NiTriShapeData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTriShapeData_ms_RTTI;

class NiTriShapeData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriShapeData::GetRTTI() const
{
    return &NiTriShapeData_ms_RTTI;
}
}   // namespace ns_NiTriShapeData_GetRTTI

// @f4 0x141bd6580
namespace ns_NiTriShapeData_IsTriShapeData {
class NiTriShapeData;

NiTriShapeData* NiTriShapeData_IsTriShapeData(NiTriShapeData* self)
{
    return self;
}
}   // namespace ns_NiTriShapeData_IsTriShapeData

// @f4 0x141bd6590
namespace ns_NiTriBasedGeomData_SetActiveTriangleCount {
class NiTriShapeData;

void NiTriBasedGeomData_SetActiveTriangleCount(NiTriShapeData*)
{
}
}   // namespace ns_NiTriBasedGeomData_SetActiveTriangleCount

// @f4 0x142af0170
namespace ns_init_NiTriShapeData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriShapeData_ms_RTTI;
extern TypeInfo NiTriBasedGeomData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriShapeData type by name.  src: STRING "NiTriShapeData"
void init_NiTriShapeData_ms_RTTI()
{
    NiRTTI_ctor(&NiTriShapeData_ms_RTTI, "NiTriShapeData", &NiTriBasedGeomData_ms_RTTI);
}
}   // namespace ns_init_NiTriShapeData_ms_RTTI
