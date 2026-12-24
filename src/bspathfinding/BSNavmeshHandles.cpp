// Functions of bspathfinding/BSNavmeshHandles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1425552f0
namespace ns_BSNavmeshVertHandle_ctor {
extern "C" uint64_t BSNavmesh_QNavmeshInfo(uint64_t value);

struct Src {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src* BSNavmeshVertHandle_ctor(Src* out, Src* in)
{
    out->unk00 = BSNavmesh_QNavmeshInfo(in->unk00);
    out->unk08 = in->unk08;
    return out;
}
}   // namespace ns_BSNavmeshVertHandle_ctor

// @f4 0x142555330
namespace ns_BSNavmeshVertHandle_Print {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char str_Nav_0x_08x_Vert_u[];

struct BSNavmeshVertHandle_Print_Struct {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

extern "C" int BSNavmeshVertHandle_Print(BSNavmeshVertHandle_Print_Struct* self, char* buffer, uint32_t value)
{
    uint32_t* p = self->unk00;
    uint32_t nav;
    if (p != nullptr) {
        nav = *p;
    } else {
        nav = 0;
    }
    uint32_t vert = self->unk08;
    return BSsprintf_char_uint64(buffer, value, str_Nav_0x_08x_Vert_u, nav, vert);
}
}   // namespace ns_BSNavmeshVertHandle_Print

// @f4 0x142555370
namespace ns_BSNavmeshTriHandle_ctor {
extern "C" uint64_t BSNavmesh_QNavmeshInfo(uint64_t value);

struct Src {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src* BSNavmeshTriHandle_ctor(Src* out, Src* in)
{
    out->unk00 = BSNavmesh_QNavmeshInfo(in->unk00);
    out->unk08 = in->unk08;
    return out;
}
}   // namespace ns_BSNavmeshTriHandle_ctor

// @f4 0x1425553b0
namespace ns_BSNavmeshTriHandle_Print {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct Location {
    const uint32_t* navmesh;
    uint16_t triangle;
};

// Prints a navmesh triangle location as "(Nav <id>, Tri <index>)" into the buffer.
int BSNavmeshTriHandle_Print(const Location* location, char* buffer, uint32_t size)
{
    return FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u)", location->navmesh ? *location->navmesh : 0, location->triangle);
}
}   // namespace ns_BSNavmeshTriHandle_Print

// @f4 0x1425553f0
namespace ns_BSNavmeshEdgeHandle_ctor {
void* BSNavmesh_QNavmeshInfo(void* navmesh);

// Copies a navmesh location: the navmesh through BSNavmesh_QNavmeshInfo, the 16-bit index at +0x8 and the 32-bit value at +0x10.
char* BSNavmeshEdgeHandle_ctor(char* target, const char* source)
{
    *reinterpret_cast<void**>(target) = BSNavmesh_QNavmeshInfo(*reinterpret_cast<void* const*>(source));
    *reinterpret_cast<uint16_t*>(target + 8) = *reinterpret_cast<const uint16_t*>(source + 8);
    *reinterpret_cast<uint32_t*>(target + 0x10) = *reinterpret_cast<const uint32_t*>(source + 0x10);
    return target;
}
}   // namespace ns_BSNavmeshEdgeHandle_ctor

// @f4 0x142555430
namespace ns_BSNavmeshEdgeHandle_Print {
extern const char str_Nav_0x_08x_Tri_u_Edge_d[];  // "(Nav 0x%08x, Tri %u, Edge %d)"

int BSsprintf_char_uint64(char* apBuffer, unsigned __int64 aiSize, char* apFormat, ...);  // BSsprintf(char*,unsigned __int64,char*,...)  // src: F4SE address library

struct BSNavmeshInfo {  // src: PDB 1.10.155
    unsigned int NavMeshID;
};

struct BSNavmeshTriHandle {  // src: PDB 1.10.155
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {  // src: PDB 1.10.155
    int iEdgeIndex;
    void Print(char* apBuffer, unsigned int aiSize);  // BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
};

// BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
void BSNavmeshEdgeHandle::Print(char* apBuffer, unsigned int aiSize)
{
    unsigned int navMeshID = pNavMeshInfo != nullptr ? pNavMeshInfo->NavMeshID : 0;
    char* buffer = apBuffer;
    unsigned int bufferSize = aiSize;
    BSsprintf_char_uint64(buffer, bufferSize, (char*)str_Nav_0x_08x_Tri_u_Edge_d, navMeshID, usTriangle, iEdgeIndex);
}
}   // namespace ns_BSNavmeshEdgeHandle_Print

// @f4 0x142555480
namespace ns_BSNavmeshTriLocation_ctor {
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);

struct Src {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Dst {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Dst* BSNavmeshTriLocation_ctor(Dst* dst, Src* src)
{
    dst->unk00 = BSNavmesh_QNavmeshInfo(src->unk00);
    dst->unk08 = src->unk08;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk18 = src->unk18;
    return dst;
}
}   // namespace ns_BSNavmeshTriLocation_ctor

// @f4 0x1425554d0
namespace ns_BSNavmeshTriLocation_Print {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavForm { uint32_t formID; };

struct NavLoc
{
    NavForm* nav;  // 0x00
    uint16_t tri;            // 0x08
    char pad[6];
    float x;                 // 0x10
    float y;                 // 0x14
    float z;                 // 0x18

    void BSNavmeshTriLocation_Print(char* buffer, uint32_t size);
};

void NavLoc::BSNavmeshTriLocation_Print(char* buffer, uint32_t size)
{
    uint32_t id = nav ? nav->formID : 0;
    FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u, (%g, %g, %g)", id, tri, x, y, z);
}
}   // namespace ns_BSNavmeshTriLocation_Print

// @f4 0x142555540
namespace ns_BSNavmeshEdgeLocation_ctor {
void* BSNavmesh_QNavmeshInfo(void* source); // copies the shared data

// src: reasoned
struct Record
{
    Record(const Record& other);

    void*    shared; // 0x00
    uint16_t flags;  // 0x08
    uint8_t  unk0A[6];
    uint32_t a;      // 0x10
    uint32_t unk14;
    uint32_t b;      // 0x18
    uint32_t c;      // 0x1C
    uint32_t d;      // 0x20
};

// Copy constructor.
Record::Record(const Record& other)
{
    shared = BSNavmesh_QNavmeshInfo(other.shared);
    flags = other.flags;
    a = other.a;
    b = other.b;
    c = other.c;
    d = other.d;
}
}   // namespace ns_BSNavmeshEdgeLocation_ctor

// @f4 0x142555590
namespace ns_BSNavmeshEdgeLocation_Print {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavMeshInfo {
    uint32_t formID;
};

struct NavMeshEdge {
    void BSNavmeshEdgeLocation_Print(char* buffer, uint32_t size);

    NavMeshInfo* navMesh;
    uint16_t triangle;
    uint8_t unk0a[6];
    int32_t edge;
    uint32_t unk14;
    float x;
    float y;
    float z;
};

// Formats the edge for debug output.
void NavMeshEdge::BSNavmeshEdgeLocation_Print(char* buffer, uint32_t size) {
    uint32_t navID = navMesh ? navMesh->formID : 0;
    FormatTextBuffer(buffer, size, "(Nav 0x%08x, Tri %u, Edge %d, (%g, %g, %g))", navID, triangle, edge, x, y, z);
}
}   // namespace ns_BSNavmeshEdgeLocation_Print
