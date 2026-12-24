// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142510190
namespace ns_BSNavmeshBounds_dtor {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

extern "C" void BSNavmeshBounds_dtor(Cls* self)
{
    if (self->unk18 != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, self->unk18);
    }
    if (self->unk20 != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, self->unk20);
    }
}
}   // namespace ns_BSNavmeshBounds_dtor

// @f4 0x142510220
namespace ns_BSNavmeshBounds_Read {
class ScrapHeap {
public:
  void *Allocate(size_t, size_t);
  void Deallocate(void *);
};
class MemoryManager {
public:
  ScrapHeap *GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
inline MemoryManager &GetManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer;
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadSigned(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUnsignedShort(unsigned short &) = 0;
};
class NiPoint3 {
public:
  float x, y, z;
  void Read(BSPathingStreamRead &stream) {
    stream.ReadFloat(x);
    stream.ReadFloat(y);
    stream.ReadFloat(z);
  }
};
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
    void Read(BSPathingStreamRead &stream) {
      stream.ReadUnsignedShort(indices[0]);
      stream.ReadUnsignedShort(indices[1]);
      stream.ReadUnsignedShort(indices[2]);
    }
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  void Read(BSPathingStreamRead &);
};

// src: PC_PDB_2019 0x142510220
void BSNavmeshBounds::Read(BSPathingStreamRead &arStream) {
  BoundingBoxMin.Read(arStream);
  BoundingBoxMax.Read(arStream);
  if (pTriangles) {
    GetManager().GetThreadScrapHeap()->Deallocate(pTriangles);
    pTriangles = 0;
  }
  if (pVertices) {
    GetManager().GetThreadScrapHeap()->Deallocate(pVertices);
    pVertices = 0;
  }
  unsigned uisize = 0;
  arStream.ReadUnsigned(uisize);
  uiNumTriangles = static_cast<unsigned short>(uisize);
  if (uiNumTriangles) {
    unsigned bytes = uiNumTriangles * unsigned(sizeof(*pTriangles));
    pTriangles = static_cast<NavMeshBoundsTriangle *>(
        GetManager().GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned short i = 0; i < uiNumTriangles; ++i)
      pTriangles[i].Read(arStream);
  }
  arStream.ReadUnsigned(uisize);
  uiNumVertices = static_cast<unsigned short>(uisize);
  if (uiNumVertices) {
    unsigned bytes = uiNumVertices * unsigned(sizeof(*pVertices));
    pVertices = static_cast<NiPoint3 *>(
        GetManager().GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned short i = 0; i < uiNumVertices; ++i)
      pVertices[i].Read(arStream);
  }
}
}   // namespace ns_BSNavmeshBounds_Read

// @f4 0x142510490
namespace ns_BSNavmeshBounds_Write {
struct UInt16Triple {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

struct FloatTriple {
    float unk00;
    float unk04;
    float unk08;
};

struct Source {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    UInt16Triple* entries16;
    FloatTriple* entriesFloat;
    uint16_t count16;
    uint16_t countFloat;
};

template <class T> struct Ref { T* p; };

struct Writer {
    virtual void unk00();
    virtual void WriteFloat(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void WriteCount(uint16_t count);
    virtual void unk28();
    virtual void WriteUInt16(uint16_t value);
};

void BSNavmeshBounds_Write(const Source* source, Writer* writer)
{
    writer->WriteFloat(source->unk00);
    writer->WriteFloat(source->unk04);
    writer->WriteFloat(source->unk08);
    writer->WriteFloat(source->unk0c);
    writer->WriteFloat(source->unk10);
    writer->WriteFloat(source->unk14);

    writer->WriteCount(source->count16);
    for (uint16_t index = 0; index < source->count16; ++index) {
        Ref<const UInt16Triple> triples = { source->entries16 };
        writer->WriteUInt16(triples.p[index].unk00);
        writer->WriteUInt16(triples.p[index].unk02);
        writer->WriteUInt16(triples.p[index].unk04);
    }

    writer->WriteCount(source->countFloat);
    for (uint16_t index = 0; index < source->countFloat; ++index) {
        Ref<const FloatTriple> triples = { source->entriesFloat };
        writer->WriteFloat(triples.p[index].unk00);
        writer->WriteFloat(triples.p[index].unk04);
        writer->WriteFloat(triples.p[index].unk08);
    }
}
}   // namespace ns_BSNavmeshBounds_Write

// @f4 0x1425105e0
namespace ns_BSNavmeshBounds_Clear {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    unsigned int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned short m28; // +0x28
    unsigned short m2a; // +0x2a
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

void BSNavmeshBounds_Clear(Object* apArg1)
{
    apArg1->m0 = 0xff7fffff;
    apArg1->m4 = 0xff7fffff;
    (&apArg1->m8)[0] = 0xff7fffff;
    apArg1->mc = 0x7f7fffff;
    apArg1->m10 = 0x7f7fffff;
    (&apArg1->m14)[0] = 0x7f7fffff;
    if (apArg1->m18 != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result2 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(result2, apArg1->m18);
        apArg1->m18 = 0;
    }
    apArg1->m28 = 0;
    if (apArg1->m20 != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result5 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(result5, apArg1->m20);
        apArg1->m20 = 0;
    }
    apArg1->m2a = 0;
}
}   // namespace ns_BSNavmeshBounds_Clear

// @f4 0x142510bf0
namespace ns_BSNavmeshBounds_CopyTo {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t size, uint32_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

struct ScrapBuffers
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* firstData;
    void* secondData;
    uint16_t count;
    uint16_t secondCount;
};

static inline ScrapHeap* GetScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
}

void BSNavmeshBounds_CopyTo(const ScrapBuffers* source, ScrapBuffers* dest)
{
    dest->unk00 = source->unk00;
    dest->unk04 = source->unk04;
    dest->unk08 = source->unk08;
    dest->unk0C = source->unk0C;
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;

    if (dest->secondData) {
        ScrapHeap_Deallocate(GetScrapHeap(), dest->secondData);
        dest->secondData = 0;
    }
    if (dest->firstData) {
        ScrapHeap_Deallocate(GetScrapHeap(), dest->firstData);
        dest->firstData = 0;
    }

    dest->count = source->count;
    if (source->count) {
        uint32_t size = source->count * 6;
        dest->firstData = ScrapHeap_Allocate(GetScrapHeap(), size, 8);
        memcpy_s(dest->firstData, size, source->firstData, size);
    }

    dest->secondCount = source->secondCount;
    if (source->secondCount) {
        uint32_t size = source->count * 12;
        dest->secondData = ScrapHeap_Allocate(GetScrapHeap(), size, 8);
        memcpy_s(dest->secondData, size, source->secondData, size);
    }
}
}   // namespace ns_BSNavmeshBounds_CopyTo

// @f4 0x142510d90
namespace ns_BSNavmeshBounds_NavMeshBoundsTriangle_Read {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Transfer(void* value);
};

// Passes the record's three 16-bit values through the stream's seventh virtual function, one after the other.
void BSNavmeshBounds_NavMeshBoundsTriangle_Read(uint16_t* values, Stream* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace ns_BSNavmeshBounds_NavMeshBoundsTriangle_Read

// @f4 0x142510de0
namespace ns_BSNavmeshBounds_NavMeshBoundsTriangle_Write {
struct VTable {
    uint64_t unk_field_1[6];
    void (*func30)(void* self, uint16_t value);
};

struct Object {
    VTable* vtable;
};

struct Source {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

extern "C" void BSNavmeshBounds_NavMeshBoundsTriangle_Write(Source* src, Object* obj)
{
    VTable* vt = obj->vtable;
    vt->func30(obj, src->unk00);
    vt = obj->vtable;
    vt->func30(obj, src->unk02);
    vt = obj->vtable;
    vt->func30(obj, src->unk04);
}
}   // namespace ns_BSNavmeshBounds_NavMeshBoundsTriangle_Write

// @f4 0x142510e30
namespace ns_BSCompressedNavmeshBounds_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Vec3
{
    float x, y, z;

    void Reset()
    {
        x = NiPoint3_ZERO;
        y = NiPoint3_ZERO_y;
        z = NiPoint3_ZERO_z;
    }
};

struct Bounds
{
    Vec3 min;     // 0x00
    Vec3 max;     // 0x0c
    uint64_t a;             // 0x18
    uint64_t b;             // 0x20
    uint16_t flags;         // 0x28

    Bounds* Init()
    {
        min.Reset();
        max.Reset();
        a = 0;
        b = 0;
        flags = 0;
        return this;
    }
};

Bounds* BSCompressedNavmeshBounds_ctor(Bounds* self)
{
    return self->Init();
}
}   // namespace ns_BSCompressedNavmeshBounds_ctor

// @f4 0x142510ea0
namespace ns_BSCompressedNavmeshBounds_dtor {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x18];
    void* m_pField18;  // 0x18
    void* m_pField20;  // 0x20
};

// src: reasoned name — frees the two owned blocks.
void BSCompressedNavmeshBounds_dtor(Self* self)
{
    MemoryManager* manager = (MemoryManager*)MemoryManager_Instance_cbuffer;

    void* block = self->m_pField18;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    manager->Deallocate(block, false);

    void* second = self->m_pField20;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    manager->Deallocate(second, false);
}
}   // namespace ns_BSCompressedNavmeshBounds_dtor

// @f4 0x142511180
namespace ns_BSCompressedNavmeshBounds_ToBSNavmeshBounds {
struct Point3 {
  float x, y, z;
  Point3 &operator=(const Point3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct ByteTriple {
  unsigned char x, y, z;
};
struct Triangle {
  unsigned short a, b, c;
};
struct PackedMesh {
  Point3 minimum, maximum;
  const ByteTriple *triangles, *vertices;
  unsigned char triangleCount, vertexCount;
};
struct Mesh {
  Point3 minimum, maximum;
  Triangle *triangles;
  Point3 *vertices;
  unsigned short triangleCount, vertexCount;
};
struct Heap;
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern float BSCompressedNavmeshBounds_fInvMaxCoordSC;
extern void MemoryManager_UpdateInitState(HeapManager *, unsigned *);
extern Heap *MemoryManager_GetThreadScrapHeap(HeapManager *);
extern void *ScrapHeap_Allocate(Heap *, unsigned __int64, unsigned);

void BSCompressedNavmeshBounds_ToBSNavmeshBounds(const PackedMesh *packed, Mesh *mesh) {
  mesh->minimum = packed->minimum;
  mesh->maximum = packed->maximum;
  mesh->triangleCount = packed->triangleCount;
  if (packed->triangleCount > 0) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    mesh->triangles = static_cast<Triangle *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer),
                      packed->triangleCount * sizeof(Triangle), 8));
    for (unsigned short i = 0; i < packed->triangleCount; ++i) {
      mesh->triangles[i].a = packed->triangles[i].x;
      mesh->triangles[i].b = packed->triangles[i].y;
      mesh->triangles[i].c = packed->triangles[i].z;
    }
  }
  mesh->vertexCount = packed->vertexCount;
  if (packed->vertexCount > 0) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    mesh->vertices = static_cast<Point3 *>(
        ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer),
                      packed->vertexCount * sizeof(Point3), 8));
    float width = packed->maximum.x - packed->minimum.x;
    float height = packed->maximum.y - packed->minimum.y;
    float depth = packed->maximum.z - packed->minimum.z;
    float xScale = width >= 1.f ? width * BSCompressedNavmeshBounds_fInvMaxCoordSC : BSCompressedNavmeshBounds_fInvMaxCoordSC;
    float yScale = height >= 1.f ? height * BSCompressedNavmeshBounds_fInvMaxCoordSC : BSCompressedNavmeshBounds_fInvMaxCoordSC;
    float zScale = depth >= 1.f ? depth * BSCompressedNavmeshBounds_fInvMaxCoordSC : BSCompressedNavmeshBounds_fInvMaxCoordSC;
    for (unsigned short i = 0; i < packed->vertexCount; ++i) {
      const ByteTriple &source = packed->vertices[i];
      Point3 &dest = mesh->vertices[i];
      dest.x = source.x * xScale + packed->minimum.x;
      dest.y = source.y * yScale + packed->minimum.y;
      dest.z = source.z * zScale + packed->minimum.z;
    }
  }
}
}   // namespace ns_BSCompressedNavmeshBounds_ToBSNavmeshBounds

// @f4 0x1425113c0
namespace ns_BSCompressedNavmeshBounds_CopyTo {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t*, int*);

static inline void* AllocateArray(uint64_t size)
{
    if ((*reinterpret_cast<uint32_t*>(&MemoryManager_Instance_uiinitFence)) != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<uint64_t*>(reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)), reinterpret_cast<int*>(reinterpret_cast<uint32_t*>(&MemoryManager_Instance_uiinitFence)));
    return (*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Allocate(size, 0, false);
}

struct Element {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;

    static void* operator new[](size_t size) { return AllocateArray(size); }
};

struct CopyData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* firstData;
    void* secondData;
    uint8_t firstCount;
    uint8_t secondCount;
};

void BSCompressedNavmeshBounds_CopyTo(CopyData* source, CopyData* dest)
{
    dest->unk00 = source->unk00;
    dest->unk04 = source->unk04;
    dest->unk08 = source->unk08;
    dest->unk0c = source->unk0c;
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;

    dest->firstCount = source->firstCount;
    if (source->firstCount != 0) {
        Element* first = new Element[source->firstCount];
        dest->firstData = first;
        memcpy_s(first, source->firstCount * sizeof(Element), source->firstData, source->firstCount * sizeof(Element));
    }

    dest->secondCount = source->secondCount;
    if (source->secondCount != 0) {
        Element* second = new Element[source->secondCount];
        dest->secondData = second;
        memcpy_s(second, source->secondCount * sizeof(Element), source->secondData, source->secondCount * sizeof(Element));
    }
}
}   // namespace ns_BSCompressedNavmeshBounds_CopyTo

// @f4 0x142511500
namespace ns_EditorNavMeshBounds_ctor {
extern "C" void BSTArrayBase_ctor(void* self);

struct BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor_Struct* EditorNavMeshBounds_ctor(BSNavmeshInfoPathBase_BSScrapArrayAllocator_ctor_Struct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x38);
    return self;
}
}   // namespace ns_EditorNavMeshBounds_ctor

// @f4 0x1425115c0
namespace ns_EditorNavMeshBounds_Clear {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    void BSTArrayBase_dtor(BSTArrayBase* base);
}

class ScrapHeap {
public:
    void Deallocate(void* ptr);
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        Clear();
        BSTArrayBase_dtor(this);
    }

    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

struct EditorNavMeshBoundsVertex {
    uint64_t unk00[2];
    BSScrapArray<void*> unk10;
};

struct EditorNavMeshBoundsTriangle {
    uint64_t unk00;
};

class EditorNavMeshBounds {
public:
    void Clear();

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// src: PC_PDB_2019 0x1425115c0
void EditorNavMeshBounds::Clear() {
    const uint32_t vertexCount = Vertices.size;
    for (uint32_t i = 0; i < vertexCount; ++i) {
        EditorNavMeshBoundsVertex* vertex = Vertices[i];
        vertex->~EditorNavMeshBoundsVertex();
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(vertex);
    }
    Vertices.Clear();

    const uint32_t triangleCount = Triangles.size;
    for (uint32_t i = 0; i < triangleCount; ++i) {
        EditorNavMeshBoundsTriangle* triangle = Triangles[i];
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(triangle);
    }
    Triangles.Clear();
}
}   // namespace ns_EditorNavMeshBounds_Clear

// @f4 0x142511810
namespace ns_EditorNavMeshBounds_Simplify {
class ScrapHeap {
public:
    void Deallocate(void* apMem) throw();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*) throw();
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap() throw();
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(0), pData(0), uiCapacity(0) {}
    void Deallocate() throw();
    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayBase_MoveItems(BSTArrayBase* self, void* apBuffer, unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount, unsigned int auiElemSize) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() { BSTArrayBase_ctor(&Base); }
    ~BSScrapArray() throw() {
        if (pData) {
            BSScrapArrayAllocator::Deallocate();
            Base.size = 0;
        }
        BSTArrayBase_dtor(&Base);
    }
    T* GetData() { return static_cast<T*>(pData); }
    T& operator[](uint32_t i) { return GetData()[i]; }
    uint32_t size() const { return Base.size; }
    void RemoveFast(const T& item) {
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; (uint32_t)i < Base.size && index == 0xFFFFFFFF; ++i)
            if (GetData()[i] == item) index = i;
        T* data = GetData();
        uint32_t remaining = Base.size - index - 1;
        uint32_t moved = remaining < 1 ? remaining : 1;
        BSTArrayBase_MoveItems(&Base, data, index, Base.size - moved, moved, sizeof(T));
        --Base.size;
    }
    BSTArrayBase Base;
};

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex {
    float Position[4];
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

class EditorNavMeshBounds {
public:
    void Simplify();
private:
    bool IsOutsideVert(const EditorNavMeshBoundsVertex* apVertex) throw();
    void GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, BSScrapArray<EditorNavMeshBoundsVertex*>* apAdjancentVerts) throw();
    float ComputeVertCollapseBoundsAreaDelta(const EditorNavMeshBoundsVertex* apVertToCollapse, const EditorNavMeshBoundsVertex* apVertToCollapseTo) const throw();
    void VertCollapse(EditorNavMeshBoundsVertex* apVertToCollapse, EditorNavMeshBoundsVertex* apVertToCollapseTo) throw();

    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
};

// src: PC_PDB_2019 0x142511810
void EditorNavMeshBounds::Simplify() {
    bool bChanged;
    do {
        bChanged = false;
        for (uint32_t i = 0; i < Vertices.size(); ++i) {
            EditorNavMeshBoundsVertex* pVert = Vertices[i];
            if (IsOutsideVert(pVert)) continue;
            BSScrapArray<EditorNavMeshBoundsVertex*> AdjacentVerts;
            GetConnectedVerts(pVert, &AdjacentVerts);
            for (uint32_t j = 0; j < AdjacentVerts.size(); ++j) {
                if (ComputeVertCollapseBoundsAreaDelta(pVert, AdjacentVerts[j]) >= -1.0f) {
                    VertCollapse(pVert, AdjacentVerts[j]);
                    Vertices.RemoveFast(pVert);
                    pVert->~EditorNavMeshBoundsVertex();
                    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(pVert);
                    bChanged = true;
                    break;
                }
            }
        }
    } while (bChanged);
}
}   // namespace ns_EditorNavMeshBounds_Simplify

// @f4 0x142511cb0
namespace ns_EditorNavMeshBounds_ToNavMeshBounds {
class ScrapHeap { public: void* ScrapHeap_Allocate(size_t, unsigned); };
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void ScrapHeap_Deallocate(ScrapHeap*, void*);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

inline ScrapHeap* GetScrapHeap() { return GetMemoryManager().GetThreadScrapHeap(); }

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 position;
    char connectivity[36];
    unsigned short index;
};
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* vertices[3];
};
class BSNavmeshBounds {
public:
    struct NavMeshBoundsTriangle { unsigned short indices[3]; };
    NiPoint3 BoundingBoxMin, BoundingBoxMax;
    NavMeshBoundsTriangle* pTriangles;
    NiPoint3* pVertices;
    unsigned short uiNumTriangles, uiNumVertices;
};
template<class T> struct BSScrapArray {
    ScrapHeap* heap;
    T* data;
    size_t capacity;
    BSTArrayBase count;
};
class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    void ToNavMeshBounds(BSNavmeshBounds* apBounds) const;
};

// src: PC_PDB_2019 0x142511cb0
void EditorNavMeshBounds::ToNavMeshBounds(BSNavmeshBounds* apBounds) const
{
    if (apBounds->pVertices) {
        ScrapHeap_Deallocate(GetScrapHeap(), apBounds->pVertices);
        apBounds->pVertices = 0;
    }
    if (apBounds->pTriangles) {
        ScrapHeap_Deallocate(GetScrapHeap(), apBounds->pTriangles);
        apBounds->pTriangles = 0;
    }
    if (!Vertices.count.size)
        return;
    apBounds->uiNumVertices = static_cast<unsigned short>(Vertices.count.size);
    const unsigned vertexCount = Vertices.count.size;
    MemoryManager& vertexMgr = GetMemoryManager();
    apBounds->pVertices = static_cast<NiPoint3*>(vertexMgr.GetThreadScrapHeap()->ScrapHeap_Allocate(vertexCount * sizeof(NiPoint3), 8));
    for (unsigned i = 0; i < Vertices.count.size; ++i) {
        apBounds->pVertices[i] = Vertices.data[i]->position;
        Vertices.data[i]->index = static_cast<unsigned short>(i);
    }
    if (!Triangles.count.size)
        return;
    apBounds->uiNumTriangles = static_cast<unsigned short>(Triangles.count.size);
    const unsigned triangleCount = Triangles.count.size;
    MemoryManager& triangleMgr = GetMemoryManager();
    apBounds->pTriangles = static_cast<BSNavmeshBounds::NavMeshBoundsTriangle*>(
        triangleMgr.GetThreadScrapHeap()->ScrapHeap_Allocate(triangleCount * sizeof(BSNavmeshBounds::NavMeshBoundsTriangle), 8));
    for (unsigned i = 0; i < Triangles.count.size; ++i) {
        BSNavmeshBounds::NavMeshBoundsTriangle& triangle = apBounds->pTriangles[i];
        triangle.indices[0] = Triangles.data[i]->vertices[0]->index;
        triangle.indices[1] = Triangles.data[i]->vertices[1]->index;
        triangle.indices[2] = Triangles.data[i]->vertices[2]->index;
    }
}
}   // namespace ns_EditorNavMeshBounds_ToNavMeshBounds

// @f4 0x142511ec0
namespace ns_EditorNavMeshBounds_FromNavMesh {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A thread's scrap heap.  src: f4decomp_symbols.json
class ScrapHeap {
public:
    void* Allocate(size_t auiSize, size_t auiAlignment);
    void Deallocate(void* apMemory);
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* ScrapAlloc(size_t auiSize, size_t auiAlignment);
    static void ScrapFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::ScrapAlloc(size_t auiSize, size_t auiAlignment)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Allocate(auiSize, auiAlignment);
}

inline void MemoryManager::ScrapFree(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Deallocate(apMemory);
}

// A point.  src: PC_PDB_2019 NiPoint3
struct NiPoint3 {
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

// A BSScrapArray<T*>.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
class Unknown_Array {
public:
    Unknown_Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_Array()
    {
        Free();
        BSTArrayBase_dtor(&base);
    }

    T** Data() const { return static_cast<T**>(allocator.data); }

    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(T* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = base.size - index - 1;
        if (count < moved) {
            moved = count;
        }
        base.MoveItems(Data(), index, base.size - moved, moved, sizeof(T*));
        --base.size;
    }

    void Add(T* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) T*(item);
        }
    }

    bool SetSize(uint32_t auiSize)
    {
        if (auiSize == 0) {
            Clear();
        } else if (auiSize != base.size && auiSize > allocator.capacity) {
            bool allocated;
            if (allocator.capacity == 0) {
                allocated = allocator.Allocate(auiSize, sizeof(T*));
            } else {
                allocated = allocator.Reallocate(auiSize, base.size, 0, 0, sizeof(T*));
            }
            if (!allocated) {
                return false;
            }
        }
        base.size = auiSize;
        return true;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The vertices of the bounds, whose SetSize is not inlined.
class Unknown_VertexArray : public Unknown_Array<EditorNavMeshBoundsVertex> {
public:
    // BSTArray<EditorNavMeshBoundsVertex*,BSScrapArrayAllocator>::SetSize  src: f4decomp_symbols.json
    bool BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_SetSize(uint32_t auiSize);
};

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 EditorNavMeshBoundsVertex
struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;
    Unknown_Array<EditorNavMeshBoundsTriangle> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 EditorNavMeshBoundsTriangle
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// A vertex of a navmesh.  src: PC_PDB_2019 BSNavmeshVertex
struct BSNavmeshVertex {
    NiPoint3 Location;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSNavmeshTriangle
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

// A BSTArray<T, BSTArrayHeapAllocator>.
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// A navmesh, up to its triangles.  src: PC_PDB_2019 BSNavmesh (layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    uint32_t uiRefCount;
    Unknown_HeapArray<BSNavmeshVertex> Vertices;
    Unknown_HeapArray<BSNavmeshTriangle> Triangles;
};

// The reference counting policy of BSTSmartPointer.  src: f4decomp_symbols.json (mangled name)
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: f4decomp_symbols.json (mangled name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// The editor's navmesh bounds.  src: PC_PDB_2019 EditorNavMeshBounds
class EditorNavMeshBounds {
public:
    void FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& apMesh);

    Unknown_VertexArray Vertices;
    Unknown_Array<EditorNavMeshBoundsTriangle> Triangles;
};

// Builds the bounds from the vertices and triangles of a navmesh, linking every vertex to its triangles and dropping
// the vertices no triangle uses.
// src: PC_PDB_2019 0x142511ec0
void EditorNavMeshBounds::FromNavMesh(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& apMesh)
{
    uint32_t vertexCount = apMesh->Vertices.size;
    Vertices.BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_SetSize(vertexCount);
    for (uint32_t i = 0; i < vertexCount; ++i) {
        EditorNavMeshBoundsVertex* vertex = new (MemoryManager::ScrapAlloc(sizeof(EditorNavMeshBoundsVertex), 8)) EditorNavMeshBoundsVertex;
        uint16_t index = static_cast<uint16_t>(i);
        vertex->Location = apMesh->Vertices[index].Location;
        vertex->iIndex = index;
        Vertices.Data()[i] = vertex;
    }
    uint32_t triangleCount = apMesh->Triangles.size;
    Triangles.SetSize(triangleCount);
    for (uint32_t i = 0; i < triangleCount; ++i) {
        EditorNavMeshBoundsTriangle* triangle = static_cast<EditorNavMeshBoundsTriangle*>(MemoryManager::ScrapAlloc(sizeof(EditorNavMeshBoundsTriangle), 8));
        uint16_t index = static_cast<uint16_t>(i);
        for (uint32_t j = 0; j < 3; ++j) {
            EditorNavMeshBoundsVertex* vertex = Vertices.Data()[apMesh->Triangles[index].Vertices[j]];
            triangle->Vertices[j] = vertex;
            if (vertex->Triangles.GetItemIndex(triangle) == 0xffffffff) {
                vertex->Triangles.Add(triangle);
            }
        }
        Triangles.Data()[i] = triangle;
    }
    for (uint32_t i = 0; i < Vertices.base.size; ++i) {
        EditorNavMeshBoundsVertex* vertex = Vertices.Data()[i];
        if (vertex->Triangles.base.size == 0) {
            vertex->Triangles.~Unknown_Array<EditorNavMeshBoundsTriangle>();
            MemoryManager::ScrapFree(vertex);
            Vertices.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace ns_EditorNavMeshBounds_FromNavMesh

// @f4 0x142512850
namespace ns_EditorNavMeshBounds_IsOutsideVert {
// src: PC_PDB_2019 0x142512850

struct EditorNavMeshBoundsTriangle;
struct EditorNavMeshBoundsVertex;

template <class T>
struct BSScrapArray {
    T operator[](unsigned int auiIndex) const { return m_pData[auiIndex]; }
    unsigned int GetSize() const { return m_uiSize; }

    char m_pad0[8];
    T* m_pData;
    char m_pad1[0x18 - 0x10];
    unsigned int m_uiSize;
};

struct EditorNavMeshBoundsVertex {
    NiPoint3 m_Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> m_Triangles;
    unsigned short m_iIndex;
    char m_pad0[0x34 - 0x32];
    unsigned int m_iEdgeCounter;
};

struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* m_pVertices[3];
};

class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> m_Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> m_Triangles;
};

bool EditorNavMeshBounds_IsOutsideVert(EditorNavMeshBounds* pThis, EditorNavMeshBoundsVertex const* apVertex)
{
    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        apVertex->m_Triangles[i]->m_pVertices[0]->m_iEdgeCounter = 0;
        apVertex->m_Triangles[i]->m_pVertices[1]->m_iEdgeCounter = 0;
        apVertex->m_Triangles[i]->m_pVertices[2]->m_iEdgeCounter = 0;
    }

    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        apVertex->m_Triangles[i]->m_pVertices[0]->m_iEdgeCounter++;
        apVertex->m_Triangles[i]->m_pVertices[1]->m_iEdgeCounter++;
        apVertex->m_Triangles[i]->m_pVertices[2]->m_iEdgeCounter++;
    }

    for (unsigned int i = 0; i < apVertex->m_Triangles.GetSize(); ++i)
    {
        for (__int64 j = 0; j < 3; ++j)
        {
            if (apVertex->m_Triangles[i]->m_pVertices[j]->m_iEdgeCounter == 1)
                return true;
        }
    }

    return false;
}
}   // namespace ns_EditorNavMeshBounds_IsOutsideVert

// @f4 0x142512950
namespace ns_EditorNavMeshBounds_GetAdjacentVerts {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void clear()
    {
        if (data) {
            size = 0;
        }
    }

    uint32_t push_back(T value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

struct GraphNode;

// Up to three neighbours of a node.
struct NodeLinks {
    GraphNode* nodes[3];
};

struct GraphNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArrayHeapAllocator links;
    BSTArrayBase linkCount;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t mark;
};

void EditorNavMeshBounds_GetAdjacentVerts(void* owner, GraphNode* node, ScrapArray<GraphNode*>* result)
{
    if (!node || !result) {
        return;
    }
    result->clear();
    uint32_t count = node->linkCount.size;
    NodeLinks** links;
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                if (entry->nodes[j]) {
                    entry->nodes[j]->mark = 0;
                }
            }
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                if (entry->nodes[j]) {
                    ++entry->nodes[j]->mark;
                }
            }
        }
    }
    for (uint32_t i = 0; i < count; ++i) {
        links = static_cast<NodeLinks**>(node->links.data);
        NodeLinks* entry = links[i];
        if (entry) {
            for (uint32_t j = 0; j < 3; ++j) {
                GraphNode* other = entry->nodes[j];
                if (other && other->mark == 1 && other != node) {
                    result->push_back(other);
                }
            }
        }
    }
}
}   // namespace ns_EditorNavMeshBounds_GetAdjacentVerts

// @f4 0x142512b20
namespace ns_EditorNavMeshBounds_GetConnectedVerts {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray of pointers.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
struct Unknown_Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < base.size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

struct EditorNavMeshBoundsTriangle;

// A vertex of the bounds and the triangles using it.  src: PC_PDB_2019 (EditorNavMeshBoundsVertex)
struct EditorNavMeshBoundsVertex {
    float Location[3];
    Unknown_Array<EditorNavMeshBoundsTriangle*> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

// A triangle of the bounds.  src: PC_PDB_2019 (EditorNavMeshBoundsTriangle)
struct EditorNavMeshBoundsTriangle {
    EditorNavMeshBoundsVertex* Vertices[3];
};

// The editor's navmesh bounds.  src: PC_PDB_2019 (EditorNavMeshBounds)
class EditorNavMeshBounds {
public:
    void GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, Unknown_Array<EditorNavMeshBoundsVertex*>* apAdjancentVerts);

    Unknown_Array<EditorNavMeshBoundsVertex*> Vertices;
    Unknown_Array<EditorNavMeshBoundsTriangle*> Triangles;
};

// Fills the array with the other vertices of every triangle using the vertex, each once.  src: PC_PDB_2019 0x142512b20
void EditorNavMeshBounds::GetConnectedVerts(const EditorNavMeshBoundsVertex* apVertex, Unknown_Array<EditorNavMeshBoundsVertex*>* apAdjancentVerts)
{
    apAdjancentVerts->Clear();
    for (uint32_t i = 0; i < apVertex->Triangles.base.size; ++i) {
        for (int32_t j = 0; j < 3; ++j) {
            EditorNavMeshBoundsVertex* vertex = apVertex->Triangles.Data()[i]->Vertices[j];
            if (vertex != apVertex && apAdjancentVerts->GetItemIndex(vertex) == 0xffffffff) {
                apAdjancentVerts->Add(vertex);
            }
        }
    }
}
}   // namespace ns_EditorNavMeshBounds_GetConnectedVerts

// @f4 0x142512c50
namespace ns_EditorNavMeshBounds_CanMakeTriangle {
// src: PC_PDB_2019 0x142512c50

struct NavMeshVertex;

struct NavMeshTrianglePtr {
    NavMeshVertex* v[3];

    bool HasVertex(NavMeshVertex* p) const {
        return v[0] == p || v[1] == p || v[2] == p;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* getData() { return (T*)data; }
    uint32_t getSize() const { return size; }
    T& operator[](uint32_t i) { return getData()[i]; }
};

class EditorNavMeshBounds;
extern bool EditorNavMeshBounds_CheckEdgeAgainstTriangle(EditorNavMeshBounds*, NavMeshVertex*, NavMeshVertex*, NavMeshTrianglePtr*);

class EditorNavMeshBounds {
public:
    uint8_t unk00[8];
    BSTArray<EditorNavMeshBounds*> children;
    uint8_t unk20[8];
    BSTArray<NavMeshTrianglePtr*> triangles;

    bool CanMakeTriangle(NavMeshVertex* apV1, NavMeshVertex* apV2, NavMeshVertex* apV3, EditorNavMeshBounds* apBounds);
};

bool EditorNavMeshBounds::CanMakeTriangle(NavMeshVertex* apV1, NavMeshVertex* apV2, NavMeshVertex* apV3, EditorNavMeshBounds* apBounds) {
    uint32_t n = triangles.getSize();
    for (uint32_t i = 0; i < n; ++i) {
        NavMeshTrianglePtr* tri = triangles[i];
        int32_t h1 = tri->HasVertex(apV1) ? 1 : 0;
        int32_t h2 = tri->HasVertex(apV2) ? 1 : 0;
        int32_t h3 = tri->HasVertex(apV3) ? 1 : 0;
        if (h1 + h2 + h3 == 3) {
            return false;
        }
        if (h1 != 1 || h3 != h1) {
            if (!EditorNavMeshBounds_CheckEdgeAgainstTriangle(this, apV1, apV3, tri)) {
                return false;
            }
        }
    }

    for (uint32_t i = 0; i < apBounds->children.getSize(); ++i) {
        if (apBounds->children[i]) {
            for (uint32_t j = 0; j < apBounds->children[i]->triangles.getSize(); ++j) {
                if (!EditorNavMeshBounds_CheckEdgeAgainstTriangle(this, apV1, apV3, apBounds->children[i]->triangles[j])) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace ns_EditorNavMeshBounds_CanMakeTriangle

// @f4 0x142513070
namespace ns_EditorNavMeshBounds_RemoveTriangle {
// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    // Index of the first element equal to the key, or -1.
    template <class K>
    uint32_t Find(const K& arKey) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct EditorNavMeshBoundsTriangle;

// src: PC_PDB_2019 (EditorNavMeshBoundsVertex; the triangles that use the vertex are listed at 0x10)
struct EditorNavMeshBoundsVertex
{
    char cVertexData[0x10];                                   // 0x00 (not used here)
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;     // 0x10
};

// src: PC_PDB_2019 (EditorNavMeshBoundsTriangle, 24 bytes)
struct EditorNavMeshBoundsTriangle
{
    EditorNavMeshBoundsVertex* Vertices[3];
};

// src: PC_PDB_2019 (EditorNavMeshBounds, 64 bytes)
class EditorNavMeshBounds
{
private:
    void RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle);

public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;        // 0x00
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;     // 0x20
};

// Unlinks a triangle from its three vertices and from the bounds.
// src: PC_PDB_2019 0x142513070
void EditorNavMeshBounds::RemoveTriangle(EditorNavMeshBoundsTriangle* apTriangle)
{
    for (unsigned int i = 0; i < 3; ++i)
        apTriangle->Vertices[i]->Triangles.RemoveFast(apTriangle->Vertices[i]->Triangles.Find(apTriangle));
    Triangles.RemoveFast(Triangles.Find(apTriangle));
}
}   // namespace ns_EditorNavMeshBounds_RemoveTriangle

// @f4 0x1425131b0
namespace ns_EditorNavMeshBounds_RemoveVertex {
struct PointerSet {
    void EditorNavMeshBounds_RemoveVertex(void* value);

    void* vtable;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the value by moving the last element into its slot.
void PointerSet::EditorNavMeshBounds_RemoveVertex(void* value) {
    uint32_t size = base.size;
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (index != 0xffffffff) {
            break;
        }
        if (static_cast<void**>(allocator.data)[i] == value) {
            index = i;
        }
    }
    uint32_t tail = size - index - 1;
    uint32_t count = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
    --base.size;
}
}   // namespace ns_EditorNavMeshBounds_RemoveVertex

// @f4 0x142513240
namespace ns_EditorNavMeshBounds_AddNewTri {
class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
};

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* object, uint32_t* state);
};

template <class T>
class BSScrapArray {
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(allocator.data)[index]) T(item);
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }

    float x;
    float y;
    float z;
};

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex {
    NiPoint3 Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    uint16_t iIndex;
    uint32_t iEdgeCounter;
};

struct EditorNavMeshBoundsTriangle {
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(size, 8);
    }

    EditorNavMeshBoundsVertex* Vertices[3];
};

class EditorNavMeshBounds {
public:
    BSScrapArray<EditorNavMeshBoundsVertex*> Vertices;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;

private:
    EditorNavMeshBoundsTriangle* AddNewTri(EditorNavMeshBoundsVertex* apVert1, EditorNavMeshBoundsVertex* apVert2, EditorNavMeshBoundsVertex* apVert3);
};

// src: PC_PDB_2019 0x142513240
EditorNavMeshBoundsTriangle* EditorNavMeshBounds::AddNewTri(EditorNavMeshBoundsVertex* apVert1, EditorNavMeshBoundsVertex* apVert2, EditorNavMeshBoundsVertex* apVert3)
{
    EditorNavMeshBoundsTriangle* pTri = new EditorNavMeshBoundsTriangle;
    // Keep the corners in a fixed winding order.
    NiPoint3 kEdge1 = apVert1->Location - apVert2->Location;
    NiPoint3 kEdge2 = apVert3->Location - apVert2->Location;
    if (kEdge1.y * kEdge2.x - kEdge1.x * kEdge2.y >= 0.0f) {
        pTri->Vertices[0] = apVert1;
        pTri->Vertices[1] = apVert2;
        pTri->Vertices[2] = apVert3;
    } else {
        pTri->Vertices[0] = apVert3;
        pTri->Vertices[1] = apVert2;
        pTri->Vertices[2] = apVert1;
    }
    apVert1->Triangles.Add(pTri);
    apVert2->Triangles.Add(pTri);
    apVert3->Triangles.Add(pTri);
    Triangles.Add(pTri);
    return pTri;
}
}   // namespace ns_EditorNavMeshBounds_AddNewTri

// @f4 0x142513470
namespace ns_BSTArray_CopyTo_EditorNavMeshBoundsTriangle {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetSize(Unknown_Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_EditorNavMeshBoundsTriangle

// @f4 0x1425135f0
namespace ns_Find_EditorNavMeshBoundsTriangle_ArrayEqualFunctor_BSScrapArrayAllocator {
// Find<EditorNavMeshBoundsTriangle *, ArrayEqualFunctor<EditorNavMeshBoundsTriangle *, EditorNavMeshBoundsTriangle *>, BSScrapArrayAllocator, EditorNavMeshBoundsTriangle *>  // src: PDB 1.10.155

struct EditorNavMeshBoundsTriangle;  // src: PDB 1.10.155

// Layout of BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>.  // src: PDB 1.10.155
struct NavBoundsArray {
    void* pScrapHeap;                       // 0x00
    EditorNavMeshBoundsTriangle** pBuffer;  // 0x08
    uint32_t uiAllocSize;                   // 0x10
    uint32_t pad14;                         // 0x14
    uint32_t iSize;                         // 0x18
};

int Find_EditorNavMeshBoundsTriangle_ArrayEqualFunctor_BSScrapArrayAllocator(const NavBoundsArray* arArray,
                  EditorNavMeshBoundsTriangle* const* arValue,
                  unsigned int aiStartIndex,
                  const void* arFunctor)
{
    unsigned int iSize = arArray->iSize;
    int result = -1;
    __int64 byteOffset = aiStartIndex;
    if (aiStartIndex < iSize)
    {
        byteOffset += byteOffset * 7;   // scale the start index to a byte offset
        do
        {
            if (result != -1)
                break;
            if (*(EditorNavMeshBoundsTriangle* const*)((char*)arArray->pBuffer + byteOffset) == *arValue)
                result = aiStartIndex;
            ++aiStartIndex;
            byteOffset += 8;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace ns_Find_EditorNavMeshBoundsTriangle_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x142513640
namespace ns_Find_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_BSTArray {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_BSTArray(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_BSTArray

// @f4 0x142513690
namespace ns_Find_EditorNavMeshBoundsVertex_ArrayEqualFunctor_BSScrapArrayAllocator {
int32_t Find_EditorNavMeshBoundsVertex_ArrayEqualFunctor_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_EditorNavMeshBoundsVertex_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x1425136e0
namespace ns_Find_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_BSTArray {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_BSTArray(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_BSTArray

// @f4 0x142513730
namespace ns_BSPathingStreamRead_Read_BSNavmeshBounds_NavMeshBoundsTriangle {
class Stream
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Read(uint16_t* value);     // 0x30

    bool BSPathingStreamRead_Read_BSNavmeshBounds_NavMeshBoundsTriangle(uint16_t* values);
};

bool Stream::BSPathingStreamRead_Read_BSNavmeshBounds_NavMeshBoundsTriangle(uint16_t* values)
{
    Read(values);
    Read(values + 1);
    Read(values + 2);
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshBounds_NavMeshBoundsTriangle

// @f4 0x142513770
namespace ns_BSPathingStreamWrite_Write_BSNavmeshBounds_NavMeshBoundsTriangle {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
};

// Writes the three 16-bit values to the stream (its seventh virtual function); answers true.
bool BSPathingStreamWrite_Write_BSNavmeshBounds_NavMeshBoundsTriangle(Stream* stream, const uint16_t* values)
{
    stream->WriteUInt16(values[0]);
    stream->WriteUInt16(values[1]);
    stream->WriteUInt16(values[2]);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshBounds_NavMeshBoundsTriangle

// @f4 0x1425137b0
namespace ns_BSScrapArray_EditorNavMeshBoundsTriangle_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_EditorNavMeshBoundsTriangle_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_EditorNavMeshBoundsTriangle_ctor

// @f4 0x1425137e0
namespace ns_BSScrapArray_EditorNavMeshBoundsVertex_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_EditorNavMeshBoundsVertex_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_EditorNavMeshBoundsVertex_ctor

// @f4 0x142513810
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_ctor

// @f4 0x142513840
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_ctor

// @f4 0x142513880
namespace ns_EditorNavMeshBoundsVertex_ctor {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Clears the two pointers at +0x10 and the 32-bit value at +0x20, then constructs the array at +0x28; returns the object.
char* EditorNavMeshBoundsVertex_ctor(char* object)
{
    *reinterpret_cast<void**>(object + 0x10) = 0;
    *reinterpret_cast<void**>(object + 0x18) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x20) = 0;
    BSTArrayBase_ctor(object + 0x28);
    return object;
}
}   // namespace ns_EditorNavMeshBoundsVertex_ctor

// @f4 0x1425138b0
namespace ns_BSScrapArray_EditorNavMeshBoundsTriangle_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_EditorNavMeshBoundsTriangle_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_EditorNavMeshBoundsTriangle_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_EditorNavMeshBoundsTriangle_dtor

// @f4 0x1425138e0
namespace ns_BSScrapArray_EditorNavMeshBoundsVertex_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_EditorNavMeshBoundsVertex_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_EditorNavMeshBoundsVertex_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_EditorNavMeshBoundsVertex_dtor

// @f4 0x142513910
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_dtor

// @f4 0x142513940
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_dtor

// @f4 0x142513980
namespace ns_EditorNavMeshBoundsVertex_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees the scrap block
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void EditorNavMeshBoundsVertex_dtor(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_EditorNavMeshBoundsVertex_dtor

// @f4 0x142513a50
namespace ns_EditorNavMeshBoundsVertex_scalar_deleting_dtor {
// src: PC_PDB_2019 0x142513a50
// BSPathfinding/BSNavmeshBounds.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct EditorNavMeshBoundsTriangle;

struct EditorNavMeshBoundsVertex
{
    NiPoint3 Location;
    BSScrapArray<EditorNavMeshBoundsTriangle*> Triangles;
    unsigned short iIndex;
    unsigned int iEdgeCounter;
};

// EditorNavMeshBoundsVertex::`scalar deleting destructor'
void* EditorNavMeshBoundsVertex_scalar_deleting_dtor(EditorNavMeshBoundsVertex* p, unsigned int uiFlags)
{
    p->EditorNavMeshBoundsVertex::~EditorNavMeshBoundsVertex();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_EditorNavMeshBoundsVertex_scalar_deleting_dtor

// @f4 0x142513ad0
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Add

// @f4 0x142513b30
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Add

// @f4 0x142513b90
namespace ns_BSTArray_AddUninitialized_EditorNavMeshBoundsTriangle {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_EditorNavMeshBoundsTriangle();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_EditorNavMeshBoundsTriangle()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_EditorNavMeshBoundsTriangle

// @f4 0x142513bd0
namespace ns_BSTArray_AddUninitialized_EditorNavMeshBoundsVertex {
struct EditorNavMeshBoundsVertex;  // EditorNavMeshBoundsVertex
class ScrapHeap;

// BSTArray<EditorNavMeshBoundsVertex*, BSScrapArrayAllocator>
struct EditorNavMeshBoundsVertexPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EditorNavMeshBoundsVertexPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EditorNavMeshBoundsVertex*));
}
}   // namespace ns_BSTArray_AddUninitialized_EditorNavMeshBoundsVertex

// @f4 0x142513c20
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_Clear

// @f4 0x142513c50
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_Clear

// @f4 0x142513ce0
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_MoveItems

// @f4 0x142513d10
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_MoveItems

// @f4 0x142513d50
namespace ns_BSPathingStream_Trait_BSNavmeshBounds_NavMeshBoundsTriangle_Read {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Transfer(void* value);
};

// Passes the three 16-bit values through the stream's seventh virtual function; answers true.
bool BSPathingStream_Trait_BSNavmeshBounds_NavMeshBoundsTriangle_Read(Stream* stream, uint16_t* values)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshBounds_NavMeshBoundsTriangle_Read

// @f4 0x142513d90
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_RemoveFast {
void BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_RemoveFast

// @f4 0x142513df0
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_RemoveFast {
// BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_RemoveFast: removes a_count pointers at a_index without preserving order: fills the gap
// with elements taken from the end of the array.

struct UnorderedPointerList
{
    void BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_RemoveFast(uint32_t a_index, uint32_t a_count);

    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void UnorderedPointerList::BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_RemoveFast(uint32_t a_index, uint32_t a_count)
{
    uint32_t size = base.size;
    uint32_t tail = size - a_index - a_count;
    uint32_t moveCount = tail < a_count ? tail : a_count;
    base.MoveItems(allocator.data, a_index, size - moveCount, moveCount, 8);
    base.size -= a_count;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_RemoveFast

// @f4 0x142513e50
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetAllocSize

// @f4 0x142513e90
namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetSize {
struct EditorNavMeshBoundsTriangle;  // EditorNavMeshBoundsTriangle
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<EditorNavMeshBoundsTriangle*, BSScrapArrayAllocator>
struct EditorNavMeshBoundsTrianglePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool EditorNavMeshBoundsTrianglePtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(EditorNavMeshBoundsTriangle*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(EditorNavMeshBoundsTriangle*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsTriangle_BSScrapArrayAllocator_SetSize

// @f4 0x142513f20
namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_SetSize {
// An array of 8-byte items preceded by one pointer-sized member.
struct PointerArray
{
    void* header;                // 0x00
    BSTArrayHeapAllocator heap;  // 0x08
    BSTArrayBase base;           // 0x18
};

bool BSScrapArrayAllocator_Allocate(PointerArray* array, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(PointerArray* array, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// Sets the item count, growing the storage when the new count does not fit.
bool BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0)
    {
        if (array->heap.data)
        {
            array->base.size = 0;
        }
    }
    else if (count == array->base.size)
    {
        ok = true;
    }
    else if (count > array->heap.capacity)
    {
        if (array->heap.capacity == 0)
        {
            ok = BSScrapArrayAllocator_Allocate(array, count, 8);
        }
        else
        {
            ok = BSScrapArrayAllocator_Reallocate(array, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok)
    {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_EditorNavMeshBoundsVertex_BSScrapArrayAllocator_SetSize

// @f4 0x142513fb0
namespace ns_BSPathingStream_Trait_BSNavmeshBounds_NavMeshBoundsTriangle_Write {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
};

// Sends each of the three 16-bit values through the stream's seventh virtual function; answers true.
bool BSPathingStream_Trait_BSNavmeshBounds_NavMeshBoundsTriangle_Write(Stream* stream, const uint16_t* values)
{
    stream->WriteUInt16(values[0]);
    stream->WriteUInt16(values[1]);
    stream->WriteUInt16(values[2]);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshBounds_NavMeshBoundsTriangle_Write
