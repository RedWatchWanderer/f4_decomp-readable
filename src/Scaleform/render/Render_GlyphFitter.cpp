// Functions of Scaleform/render/Render_GlyphFitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "layout/Render_ArrayPaged_VertexType.h"

// @f4 0x1424764d0  Scaleform/render/Render_GlyphFitter.cpp:34
namespace ns_Scaleform_Render_GlyphFitter_ctor {
struct GlyphFitter;
struct Object2;

struct GlyphFitter
{
    void* m0; // +0x0
    int NominalFontHeight; // +0x8
    uint8_t padc[0x4];
    void* LHeap_pHeap; // +0x10
    __int64 LHeap_Granularity; // +0x18
    uint8_t pad20[0x18];
    void* Contours_pHeap; // +0x38
    void* Contours_Size; // +0x40
    void* Contours_NumPages; // +0x48
    void* Contours_MaxPages; // +0x50
    void* Contours_Pages; // +0x58
    void* Vertices_pHeap; // +0x60
    void* Vertices_Size; // +0x68
    void* Vertices_NumPages; // +0x70
    void* Vertices_MaxPages; // +0x78
    void* Vertices_Pages; // +0x80
    void* Events_pHeap; // +0x88
    void* Events_Size; // +0x90
    void* Events_Array; // +0x98
    void* LerpPairs_pHeap; // +0xa0
    void* LerpPairs_Size; // +0xa8
    void* LerpPairs_NumPages; // +0xb0
    void* LerpPairs_MaxPages; // +0xb8
    void* LerpPairs_Pages; // +0xc0
    void* LerpRampX_pHeap; // +0xc8
    void* LerpRampX_Size; // +0xd0
    void* LerpRampX_Array; // +0xd8
    void* LerpRampY_pHeap; // +0xe0
    void* LerpRampY_Size; // +0xe8
    void* LerpRampY_Array; // +0xf0
    uint8_t padf8[0x18];
    void* m110; // +0x110
    void* m118; // +0x118
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* pLastPage; // +0x18
    void* MaxPages; // +0x20
};

extern unsigned char Scaleform_Render_GlyphFitter_vftable[];

GlyphFitter* Scaleform_Render_GlyphFitter_ctor(GlyphFitter* apArg1, void* heap, int nominalFontHeight)
{
    apArg1->NominalFontHeight = nominalFontHeight;
    apArg1->m0 = Scaleform_Render_GlyphFitter_vftable;
    (&apArg1->LHeap_pHeap)[0] = heap;
    (&apArg1->LHeap_Granularity)[0] = 0x2000;
    Object2* sub = (Object2*)&apArg1->LHeap_pHeap;
    sub->m10 = 0;
    sub->pLastPage = 0;
    sub->MaxPages = 0;
    apArg1->Contours_pHeap = sub;
    apArg1->Contours_Size = 0;
    apArg1->Contours_NumPages = 0;
    apArg1->Contours_MaxPages = 0;
    apArg1->Contours_Pages = 0;
    (&apArg1->Vertices_pHeap)[0] = sub;
    apArg1->Vertices_Size = 0;
    apArg1->Vertices_NumPages = 0;
    apArg1->Vertices_MaxPages = 0;
    apArg1->Vertices_Pages = 0;
    (&apArg1->Events_pHeap)[0] = sub;
    apArg1->Events_Size = 0;
    apArg1->Events_Array = 0;
    (&apArg1->LerpPairs_pHeap)[0] = sub;
    apArg1->LerpPairs_Size = 0;
    apArg1->LerpPairs_NumPages = 0;
    apArg1->LerpPairs_MaxPages = 0;
    apArg1->LerpPairs_Pages = 0;
    (&apArg1->LerpRampX_pHeap)[0] = sub;
    apArg1->LerpRampX_Size = 0;
    apArg1->LerpRampX_Array = 0;
    (&apArg1->LerpRampY_pHeap)[0] = sub;
    apArg1->LerpRampY_Size = 0;
    apArg1->LerpRampY_Array = 0;
    apArg1->m110 = 0;
    apArg1->m118 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_ctor

// @f4 0x1424765a0  Scaleform/render/render_containers.h:230
// Eight-byte queue element.
struct QueueSlot
{
    uint64_t value;
};

// Queue stored in blocks of four slots; the block table sits at 0x20.
struct BlockedQueue
{
    uint8_t headerData[0x20];
    QueueSlot** Pages;  // 0x20
};

// Address of the slot at index.
QueueSlot* Scaleform_Render_ArrayPaged_operator_index_ContourType(BlockedQueue* queue, size_t index)
{
    return &queue->Pages[index >> 2][index & 3];
}

// @f4 0x1424765c0  Scaleform/render/render_containers.h:230
uint64_t Scaleform_Render_ArrayPaged_operator_index_GlyphFitter_VertexType(layout::Render_ArrayPaged_VertexType* self, uint64_t i)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->Pages);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((i >> 4) * 8));
    return value2 + (static_cast<uint64_t>((static_cast<uint32_t>(i) & 15)) * 4);
}

// @f4 0x1424765e0  Scaleform/render/render_containers.h:536
// A small record whose third field holds a base value callers offset into.
struct UnkRecord {
    void* pHeap;
    void* Size;
    uint64_t Array;
};

// Returns the record's base value plus the caller's offset.
uint64_t Scaleform_Render_ArrayUnsafe_unsigned_char_operator_index(UnkRecord* record, uint64_t offset) {
    return record->Array + offset;
}

// @f4 0x1424765f0
extern uint8_t Scaleform_Render_TessBase_vftable[];
void Scaleform_Render_LinearHeap_ClearAndRelease(uint64_t);
void operator_delete_BGSAIWorldLocation(uint64_t);

uint64_t * Scaleform_Render_GlyphFitter_scalar_deleting_dtor(uint64_t *argument1,uint32_t argument2)

{
  Scaleform_Render_LinearHeap_ClearAndRelease((uint64_t)(argument1 + 2));
  *argument1 = (uint64_t)Scaleform_Render_TessBase_vftable;
  if ((argument2 & 1) != 0) {
    operator_delete_BGSAIWorldLocation((uint64_t)(argument1));
  }
  return argument1;
}

// @f4 0x142476630  Scaleform/render/Render_GlyphFitter.h:65
void Scaleform_Render_GlyphFitter_LineTo();

void Scaleform_Render_GlyphFitter_AddVertex(void)
{
    Scaleform_Render_GlyphFitter_LineTo();
    return;
}

// @f4 0x142476640  Scaleform/render/render_containers.h:240
namespace ns_Scaleform_Render_ArrayPaged_Back_ContourType {
struct Scaleform_Render_ArrayPaged
{
    uint8_t unknown000[8];
    uint64_t Size;
    uint8_t unknown010[0x10];
    uint64_t** Pages;
};

uint64_t* Scaleform_Render_ArrayPaged_Back_ContourType(Scaleform_Render_ArrayPaged* object)
{
    uint64_t index = object->Size - 1;
    uint64_t bucket = index >> 2;
    uint64_t slot = index & 3;
    return object->Pages[bucket] + slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_Back_ContourType

// @f4 0x142476660  Scaleform/render/render_containers.h:240
struct SegmentedStack
{
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    uint32_t** Pages;
};

uint32_t* Scaleform_Render_ArrayPaged_Back_VertexType(SegmentedStack* stack)
{
    const size_t index = stack->Size - 1;
    return &stack->Pages[index / 16][index % 16];
}

// @f4 0x142476680  Scaleform/render/render_containers.h:194
void Scaleform_Render_ArrayPaged_Clear(layout::Render_ArrayPaged_VertexType* rcx)
{
    rcx->Size = 0;
}

// @f4 0x142476690  Scaleform/render/Render_GlyphFitter.cpp:39
namespace ns_Scaleform_Render_GlyphFitter_Clear {
struct Block
{
    char pad00[0x30];
    uint64_t Contours_Size, Contours_NumPages, Contours_MaxPages, Contours_Pages;
    uint64_t Vertices_pHeap;
    uint64_t Vertices_Size, Vertices_NumPages, Vertices_MaxPages, Vertices_Pages;
    uint64_t Events_pHeap;
    uint64_t Events_Size, Events_Array;
    uint64_t LerpPairs_pHeap;
    uint64_t LerpPairs_Size, LerpPairs_NumPages, LerpPairs_MaxPages, LerpPairs_Pages;
    uint64_t LerpRampX_pHeap;
    uint64_t LerpRampX_Size, LerpRampX_Array;
    uint64_t LerpRampY_pHeap;
    uint64_t LerpRampY_Size, LerpRampY_Array;
};

void Scaleform_Render_LinearHeap_ClearAndRelease(Block* block);

struct GlyphFitter { char pad[0x10]; Block block; };
void Scaleform_Render_GlyphFitter_Clear(GlyphFitter* self)
{

    self->block.Contours_MaxPages = 0;
    self->block.Contours_NumPages = 0;
    self->block.Contours_Size = 0;
    self->block.Contours_Pages = 0;
    self->block.Vertices_MaxPages = 0;
    self->block.Vertices_NumPages = 0;
    self->block.Vertices_Size = 0;
    self->block.Vertices_Pages = 0;
    self->block.Events_Size = 0;
    self->block.Events_Array = 0;
    self->block.LerpPairs_MaxPages = 0;
    self->block.LerpPairs_NumPages = 0;
    self->block.LerpPairs_Size = 0;
    self->block.LerpPairs_Pages = 0;
    self->block.LerpRampX_Size = 0;
    self->block.LerpRampX_Array = 0;
    self->block.LerpRampY_Size = 0;
    self->block.LerpRampY_Array = 0;
    Scaleform_Render_LinearHeap_ClearAndRelease(&self->block);
}
}   // namespace ns_Scaleform_Render_GlyphFitter_Clear

// @f4 0x142476710  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_ContourType

// @f4 0x142476730  Scaleform/render/render_containers.h:199
namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType {
class StandInClass {
public:
    void Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType();
};

void StandInClass::Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_ClearAndRelease_GlyphFitter_VertexType

// @f4 0x142476750  Scaleform/render/render_containers.h:503
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_ClearAndRelease {
struct Scaleform_Render_ArrayUnsafe_unsigned_char
{
	char pad00[0x8];
	unsigned __int64 Size;
	unsigned __int64 Array;
};


void Scaleform_Render_ArrayUnsafe_unsigned_char_ClearAndRelease(Scaleform_Render_ArrayUnsafe_unsigned_char* apThis)
{
	apThis->Size = 0;
	apThis->Array = 0;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_ClearAndRelease

// @f4 0x142476760  Scaleform/render/render_containers.h:503
// Scaleform_Render_ArrayUnsafe_short_ClearAndRelease: clears the two pointers at +8 and +0x10.

struct PointerPairHolder
{
    void Scaleform_Render_ArrayUnsafe_short_ClearAndRelease();

    void* unk00;
    void* Size;
    void* Array;
};

void PointerPairHolder::Scaleform_Render_ArrayUnsafe_short_ClearAndRelease()
{
    Size = 0;
    Array = 0;
}

// @f4 0x142476770  Scaleform/render/Render_GlyphFitter.cpp:84
struct Sizer {
    char pad[0x110]; float StartX, StartY, LastXf, LastYf;
    void Scaleform_Render_GlyphFitter_LineTo(float, float);
    void Scaleform_Render_GlyphFitter_ClosePath();
};
void Sizer::Scaleform_Render_GlyphFitter_ClosePath() {
    if (LastXf != StartX || LastYf != StartY) Scaleform_Render_GlyphFitter_LineTo(StartX, StartY);
}

// @f4 0x1424767b0  Scaleform/render/Render_GlyphFitter.h:72
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_FinalizePath()
{
}

// @f4 0x142476920  Scaleform/render/Render_GlyphFitter.h:66
namespace ns_Scaleform_Render_GlyphFitter_GetLastX {
// Scaleform::Render::GlyphFitter // src: PDB 1.10.155
struct GlyphFitter {
    char pad[0x118];
    float LastXf; // src: PDB 1.10.155
};

float Scaleform_Render_GlyphFitter_GetLastX(GlyphFitter* pGlyphFitter) // src: PDB 1.10.155
{
    return pGlyphFitter->LastXf;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_GetLastX

// @f4 0x142476930  Scaleform/render/Render_GlyphFitter.h:67
namespace ns_Scaleform_Render_GlyphFitter_GetLastY {
// Scaleform_Render_GlyphFitter_GetLastY: returns the float at +0x11C.
// src: reasoned (name unknown)
struct GlyphFitter {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t LHeap_pHeap;  // 10
    uint64_t LHeap_Granularity;  // 18
    uint64_t LHeap_pPagePool;  // 20
    uint64_t LHeap_pLastPage;  // 28
    uint64_t LHeap_MaxPages;  // 30
    uint64_t Contours_pHeap;  // 38
    uint64_t Contours_Size;  // 40
    uint64_t Contours_NumPages;  // 48
    uint64_t Contours_MaxPages;  // 50
    uint64_t Contours_Pages;  // 58
    uint64_t Vertices_pHeap;  // 60
    uint64_t Vertices_Size;  // 68
    uint64_t Vertices_NumPages;  // 70
    uint64_t Vertices_MaxPages;  // 78
    uint64_t Vertices_Pages;  // 80
    uint64_t Events_pHeap;  // 88
    uint64_t Events_Size;  // 90
    uint64_t Events_Array;  // 98
    uint64_t LerpPairs_pHeap;  // A0
    uint64_t LerpPairs_Size;  // A8
    uint64_t LerpPairs_NumPages;  // B0
    uint64_t LerpPairs_MaxPages;  // B8
    uint64_t LerpPairs_Pages;  // C0
    uint64_t LerpRampX_pHeap;  // C8
    uint64_t LerpRampX_Size;  // D0
    uint64_t LerpRampX_Array;  // D8
    uint64_t LerpRampY_pHeap;  // E0
    uint64_t LerpRampY_Size;  // E8
    uint64_t LerpRampY_Array;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    float LastXf;  // 118
    float    LastYf;  // 11C

    float Scaleform_Render_GlyphFitter_GetLastY();
};

float GlyphFitter::Scaleform_Render_GlyphFitter_GetLastY()
{
    return LastYf;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_GetLastY

// @f4 0x142476940  Scaleform/render/Render_GlyphFitter.h:79
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_GetMesh()
{
}

// @f4 0x142476950  Scaleform/render/Render_GlyphFitter.h:76
// Returns a null value for this interface slot.
int Scaleform_Render_GlyphFitter_GetMeshCount()
{
    return 0;
}

// @f4 0x142476960  Scaleform/render/Render_GlyphFitter.h:78
// Scaleform_Render_GlyphFitter_GetMeshTriangleCount: returns zero; no arguments, no calls.
int Scaleform_Render_GlyphFitter_GetMeshTriangleCount()
{
    return 0;
}

// @f4 0x142476970  Scaleform/render/Render_GlyphFitter.h:77
int Scaleform_Render_GlyphFitter_GetMeshVertexCount()
{
    return 0;
}

// @f4 0x142476980  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_GlyphFitter_VertexType {
struct UnkObject {
    uint64_t pHeap;
    void* Size;
};

void* Scaleform_Render_ArrayPaged_GetSize_GlyphFitter_VertexType(UnkObject* self) {
    return self->Size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_GlyphFitter_VertexType

// @f4 0x142476990  Scaleform/render/render_containers.h:531
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_GetSize {
struct UnkObject {
    uint64_t pHeap;
    void* Size;
};

void* Scaleform_Render_ArrayUnsafe_unsigned_char_GetSize(UnkObject* self) {
    return self->Size;
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_GetSize

// @f4 0x1424769a0  Scaleform/render/Render_GlyphFitter.h:81
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_GetTrianglesI16()
{
}

// @f4 0x1424769b0  Scaleform/render/Render_GlyphFitter.h:75
// Name unknown: trivial zero-returning leaf.
int Scaleform_Render_GlyphFitter_GetVertexCount() { return 0; }

// @f4 0x1424769c0  Scaleform/render/Render_GlyphFitter.h:80
// Returns zero.
int Scaleform_Render_GlyphFitter_GetVertices() { return 0; }

// @f4 0x1424769d0  Scaleform/render/Render_GlyphFitter.cpp:68
namespace ns_Scaleform_Render_GlyphFitter_LineTo {
namespace Scaleform {
namespace Render {

struct GlyphVertex
{
    int16_t x;
    int16_t y;
};

struct ContourRecord
{
    char pad00[4];
    uint32_t NumVertices;
};

struct ContourArray
{
    char pad00[8];
    uint64_t Size;               // 0x08
    uint64_t NumPages;           // 0x10
    char pad18[0x20 - 0x18];
    ContourRecord** Pages;       // 0x20
};

struct VertexArray
{
    char pad00[8];
    uint64_t Size;               // 0x08
    uint64_t NumPages;           // 0x10
    char pad18[0x20 - 0x18];
    GlyphVertex** Pages;         // 0x20
};

void Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(void* vertices, uint64_t block);

class GlyphFitter
{
public:
    void LineTo(float x, float y);

private:
    char pad00[0x38];
    ContourArray Contours;       // 0x38
    VertexArray Vertices;        // 0x60
    char pad88[0x118 - 0x88];
    float LastXf;                // 0x118
    float LastYf;                // 0x11c
};

// src: PC_PDB_2019 0x1424769d0
void GlyphFitter::LineTo(float x, float y)
{
    VertexArray* pVertices = &Vertices;
    uint64_t size = pVertices->Size;
    GlyphVertex* last = &pVertices->Pages[(size - 1) >> 4][(size - 1) & 0xf];

    GlyphVertex tv;
    tv.x = (int16_t)x;
    tv.y = (int16_t)y;
    if (tv.x != last->x || tv.y != last->y)
    {
        uint64_t block = size >> 4;
        if (block >= pVertices->NumPages)
            Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(pVertices, block);
        pVertices->Pages[block][pVertices->Size & 0xf] = tv;
        ++pVertices->Size;

        ContourArray* pContours = &Contours;
        uint64_t contourIndex = pContours->Size - 1;
        ++pContours->Pages[contourIndex >> 2][contourIndex & 3].NumVertices;
    }

    LastXf = x;
    LastYf = y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_GlyphFitter_LineTo

// @f4 0x142476ab0  Scaleform/render/Render_GlyphFitter.cpp:51
namespace ns_Scaleform_Render_GlyphFitter_MoveTo {
struct ContourType
{
	uint32_t StartVertex;  // 00
	uint32_t NumVertices;   // 04
};

struct VertexType
{
	int16_t x;  // 00
	int16_t y;  // 02
};

struct HashTbl
{
	void PushBack(const ContourType& a_value);

	uint64_t      pHeap;     // 00
	size_t        Size;      // 08
	size_t        NumPages;  // 10
	uint64_t      MaxPages;     // 18
	ContourType** Pages;     // 20
};

struct LocalHashTbl
{
	void PushBack(const VertexType& a_value);

	uint64_t     pHeap;     // 00
	size_t       Size;      // 08
	size_t       NumPages;  // 10
	uint64_t     MaxPages;     // 18
	VertexType** Pages;     // 20
};

void* ReserveSlot(HashTbl* a_table, size_t a_page);
void* LocalReserveSlot(LocalHashTbl* a_table, size_t a_page);

inline void HashTbl::PushBack(const ContourType& a_value)
{
	size_t page = Size >> 2;
	if (page >= NumPages)
		ReserveSlot(this, page);
	Pages[page][Size & 3] = a_value;
	++Size;
}

inline void LocalHashTbl::PushBack(const VertexType& a_value)
{
	size_t page = Size >> 4;
	if (page >= NumPages)
		LocalReserveSlot(this, page);
	Pages[page][Size & 0xF] = a_value;
	++Size;
}

class GlyphFitter
{
public:
	void Scaleform_Render_GlyphFitter_MoveTo(float a_x, float a_y);

	uint8_t           unk000[0x38];
	HashTbl Contours;  // 38
	LocalHashTbl Vertices;  // 60
	uint8_t           unk088[0x88];
	float             StartX;     // 110
	float             StartY;     // 114
	float             LastXf;    // 118
	float             LastYf;    // 11C
};

void GlyphFitter::Scaleform_Render_GlyphFitter_MoveTo(float a_x, float a_y)
{
	ContourType c;
	c.StartVertex = static_cast<uint32_t>(Vertices.Size);
	c.NumVertices = 1;
	VertexType vertex;
	vertex.x = static_cast<int16_t>(a_x);
	vertex.y = static_cast<int16_t>(a_y);
	Contours.PushBack(c);
	Vertices.PushBack(vertex);
	StartX = a_x;
	StartY = a_y;
	LastXf = a_x;
	LastYf = a_y;
}
}   // namespace ns_Scaleform_Render_GlyphFitter_MoveTo

// @f4 0x142476bc0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_ContourType {
struct Scaleform_Render_ArrayPaged
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    uint64_t** Pages;
};

void Scaleform_Render_ArrayPaged_allocPage_ContourType(Scaleform_Render_ArrayPaged* object, uint64_t blockIndex);

void Scaleform_Render_ArrayPaged_PushBack_ContourType(Scaleform_Render_ArrayPaged* object, uint64_t* val)
{
    uint64_t blockIndex = object->Size >> 2;
    if (blockIndex >= object->NumPages)
        Scaleform_Render_ArrayPaged_allocPage_ContourType(object, blockIndex);
    uint32_t slot = (uint32_t)object->Size & 3;
    object->Pages[blockIndex][slot] = *val;
    ++object->Size;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_ContourType

// @f4 0x142476c20  Scaleform/render/render_containers.h:204
uint64_t Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(layout::Render_ArrayPaged_VertexType*, uint64_t);

uint32_t Scaleform_Render_ArrayPaged_PushBack_GlyphFitter_VertexType(layout::Render_ArrayPaged_VertexType* self, uint64_t val)
{
    const uint64_t value151 = self->Size;
    const uint64_t value291 = self->NumPages;
    if (!((value151 >> 4) < value291)) {
        Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(self, (value151 >> 4));
    }
    const uint32_t value431 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uint64_t>(self) + 0x8);
    const uint64_t value461 = reinterpret_cast<uint64_t>(self->Pages);
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(val);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value461 + ((value151 >> 4) * 8));
    *reinterpret_cast<uint32_t*>(value521 + (static_cast<uint64_t>((value431 & 15)) * 4)) = value501;
    self->Size = (self->Size + 1);
    return value501;
}

// @f4 0x142476c80  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_Resize {
struct Heap;
void* Scaleform_Render_LinearHeap_Alloc(Heap* heap, size_t size);

// A zero-filled byte buffer that only grows; its storage comes from a heap that is released as a whole.
struct Scaleform_Render_ArrayUnsafe_unsigned_char {
    void Scaleform_Render_ArrayUnsafe_unsigned_char_Resize(size_t newSize);

    Heap* pHeap;
    size_t Size;
    void* Array;
};

// Sets the buffer's size. Growing allocates a new zeroed block and copies the old contents into it.
void Scaleform_Render_ArrayUnsafe_unsigned_char::Scaleform_Render_ArrayUnsafe_unsigned_char_Resize(size_t newSize)
{
    if (newSize > Size) {
        void* newData = Scaleform_Render_LinearHeap_Alloc(pHeap, newSize);
        memset(newData, 0, newSize);
        if (Array && Size) {
            memcpy(newData, Array, Size);
        }
        Array = newData;
        Size = newSize;
    } else {
        Size = newSize;
    }
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_unsigned_char_Resize

// @f4 0x142476d00  Scaleform/render/render_containers.h:511
namespace ns_Scaleform_Render_ArrayUnsafe_short_Resize {
// Scaleform::Render::LinearHeap::Alloc  // src: PDB 1.10.155
extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* pHeap, __int64 size);

// memset_0  // src: PDB 1.10.155
extern "C" void* memset_2(void* dest, int c, __int64 count);

// memcpy_0  // src: PDB 1.10.155
extern "C" void* memcpy_2(void* dest, const void* src, __int64 count);

// Scaleform::Render::ArrayUnsafe<short>  // src: PDB 1.10.155
struct Scaleform_Render_ArrayUnsafe_short {
    void* pHeap;        // +0x00
    unsigned __int64 Size;       // +0x08
    short* Array;       // +0x10
};

// Scaleform::Render::ArrayUnsafe<short>::Resize  // src: PDB 1.10.155
void Scaleform_Render_ArrayUnsafe_short_Resize(Scaleform_Render_ArrayUnsafe_short* thisPtr, unsigned __int64 size) {
    if (size > thisPtr->Size) {
        unsigned __int64 byteSize = size * 2;
        void* pNew = Scaleform_Render_LinearHeap_Alloc(thisPtr->pHeap, byteSize);
        memset_2(pNew, 0, byteSize);
        short* pOld = thisPtr->Array;
        if (pOld != nullptr) {
            unsigned __int64 oldSize = thisPtr->Size;
            if (oldSize != 0) {
                memcpy_2(pNew, pOld, oldSize * 2);
            }
        }
        thisPtr->Array = (short*)pNew;
        thisPtr->Size = size;
    } else {
        thisPtr->Size = size;
    }
}
}   // namespace ns_Scaleform_Render_ArrayUnsafe_short_Resize

// @f4 0x142476d90  Scaleform/render/Render_GlyphFitter.h:74
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)

Arg1* Scaleform_Render_GlyphFitter_StretchTo(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}

// @f4 0x142476db0  Scaleform/render/Render_GlyphFitter.h:73
// Does nothing (an empty override or callback).
void Scaleform_Render_GlyphFitter_Transform()
{
}

// @f4 0x142476dc0  Scaleform/render/render_containers.h:526
// A byte buffer with its length.  src: reasoned name
struct ByteBuffer
{
    char pHeap[8];  // +0x00
    size_t Size;   // +0x08
    void* Array;      // +0x10
};

// Clears the buffer's payload.  src: reasoned name
void Scaleform_Render_ArrayUnsafe_unsigned_char_Zero(ByteBuffer* self)
{
    memset(self->Array, 0, self->Size);
}

// @f4 0x142476dd0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_ContourType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct Scaleform_Render_ArrayPaged {
    void* pHeap;
    unsigned char pad08[8];
    unsigned long long NumPages;
    unsigned long long MaxPages;
    void** Pages;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot(Scaleform_Render_ArrayPaged* table, unsigned long long nb)
{
    if (nb >= table->MaxPages) {
        if (table->Pages != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, table->MaxPages * 16);
            memcpy_2(grown, table->Pages, table->NumPages * 8);
            table->Pages = grown;
            table->MaxPages = table->MaxPages + table->MaxPages;
        } else {
            table->MaxPages = 0x4;
            table->Pages = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x20);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x20);
    table->Pages[nb] = slot;
    table->NumPages = table->NumPages + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_ContourType

// @f4 0x142476e70  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct Scaleform_Render_ArrayPaged {
    void* pHeap;
    unsigned char pad08[8];
    unsigned long long NumPages;
    unsigned long long MaxPages;
    void** Pages;
};

extern "C" void* Scaleform_Render_LinearHeap_Alloc(void* allocator, unsigned long long size);
extern "C" void* memcpy_2(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* LocalReserveSlot(Scaleform_Render_ArrayPaged* table, unsigned long long nb)
{
    if (nb >= table->MaxPages) {
        if (table->Pages != 0) {
            void** grown = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, table->MaxPages * 16);
            memcpy_2(grown, table->Pages, table->NumPages * 8);
            table->Pages = grown;
            table->MaxPages = table->MaxPages + table->MaxPages;
        } else {
            table->MaxPages = 0x10;
            table->Pages = (void**)Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x80);
        }
    }
    void* slot = Scaleform_Render_LinearHeap_Alloc(table->pHeap, 0x40);
    table->Pages[nb] = slot;
    table->NumPages = table->NumPages + 1;
    return slot;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType

// @f4 0x142476f10  Scaleform/render/Render_GlyphFitter.cpp:111
namespace ns_Scaleform_Render_GlyphFitter_computeBounds {
// src: PC_PDB_2019 0x142476f10
// Scaleform/Render/Render_GlyphFitter.cpp

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef short SInt16;
typedef unsigned char UByte;

namespace Render
{
class MemoryHeap;

class LinearHeap
{
public:
    struct PageType;

    MemoryHeap* pHeap;
    PageType* pPagePool;
    PageType* pLastPage;
    UPInt MaxPages;
    UPInt Granularity;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageSh][i & PageMask]; }

private:
    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    UPInt Size;
    T* Data;
};

class TessBase
{
public:
    virtual ~TessBase() {}
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW = 1,
        DirCCW = 2
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    struct VertexType
    {
        SInt16 x, y;
    };

    void computeBounds();

    int NominalFontHeight;
    LinearHeap LHeap;
    ArrayPaged<ContourType, 2, 4> Contours;
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    SInt16 MinX;
    SInt16 MinY;
    SInt16 MaxX;
    SInt16 MaxY;
    DirType Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
    float StartX;
    float StartY;
    float LastXf;
    float LastYf;
};

void GlyphFitter::computeBounds()
{
    MinX = 32767;
    MinY = 32767;
    MaxX = -32767;
    MaxY = -32767;

    SInt16 minX = MinX;
    SInt16 minY = MinY;
    SInt16 maxX = MaxX;
    SInt16 maxY = MaxY;

    for (UPInt i = 0; i < Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if (c.NumVertices > 2)
        {
            int sum = 0;
            VertexType v1 = Vertices[c.StartVertex + c.NumVertices - 1];
            for (UPInt j = 0; j < c.NumVertices; ++j)
            {
                const VertexType& v2 = Vertices[c.StartVertex + j];
                if (v2.x < minX) minX = v2.x;
                if (v2.y < minY) minY = v2.y;
                if (v2.x > maxX) maxX = v2.x;
                if (v2.y > maxY) maxY = v2.y;
                sum += v1.x * v2.y - v1.y * v2.x;
                v1 = v2;
            }
            if (minX < MinX || minY < MinY || maxX > MaxX || maxY > MaxY)
            {
                MinX = minX;
                MinY = minY;
                MaxX = maxX;
                MaxY = maxY;
                Direction = (sum > 0) ? DirCCW : DirCW;
            }
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_GlyphFitter_computeBounds

// @f4 0x1424770c0  Scaleform/render/Render_GlyphFitter.cpp:230
namespace ns_Scaleform_Render_GlyphFitter_computeLerpRamp {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.cpp, GlyphFitter::computeLerpRamp
// src: Scaleform GFx 4.3.28, Src/Render/Render_Containers.h (ArrayUnsafe), Src/Kernel/SF_ArrayPaged.h
// src: PC_PDB_2019 0x1424770c0

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef short SInt16;
typedef unsigned char UByte;

class LinearHeap { public: void* Alloc(UPInt size); };

template<class T> class ArrayUnsafe
{
public:
    void Resize(UPInt size)
    {
        if(size > Size)
        {
            T* newArray = (T*)pHeap->Alloc(size * sizeof(T));
            memset(newArray, 0, size * sizeof(T));
            if (Array && Size)
                memcpy(newArray, Array, Size * sizeof(T));
            Array = newArray;
        }
        Size = size;
    }
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

struct VertexType { SInt16 x, y; };

template<class T, int PageShift, int PtrPoolInc> class ArrayPaged
{
public:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    void Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(UPInt nb);
    inline T* acquireDataPtr()
    {
        UPInt np = Size >> PageShift;
        if(np >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(np);
        return Pages[np] + (Size & PageMask);
    }
    void Clear() { Size = 0; }
    void PushBack(const T& val) { *acquireDataPtr() = val; ++Size; }
    void PopBack() { if(Size) { --Size; } }
    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    T& At(UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return At(Size - 1); }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

class GlyphFitter
{
public:
    enum FitDir { FitX = 1, FitY = 2 };
    enum DirType { DirCW = 1, DirCCW = 2 };
    void computeLerpRamp(FitDir dir, int unitsPerPixel, int middle, int lowerCaseTop, int upperCaseTop);
    int snapToPixel(int x, int unitsPerPixel)
    {
        return (x + SnappedHeight) / unitsPerPixel * unitsPerPixel - SnappedHeight;
    }

    char pad0[8];
    int NominalFontHeight;
    char LHeapPad[40];
    char ContoursPad[40];
    char VerticesPad[40];
    ArrayUnsafe<UByte> Events;
    ArrayPaged<VertexType, 4, 16> LerpPairs;
    ArrayUnsafe<SInt16> LerpRampX;
    ArrayUnsafe<SInt16> LerpRampY;
    short MinX, MinY, MaxX, MaxY;
    int Direction;
    int UnitsPerPixelX;
    int UnitsPerPixelY;
    int SnappedHeight;
};

void GlyphFitter::computeLerpRamp(FitDir dir, int unitsPerPixel, int middle,
                                  int lowerCaseTop, int upperCaseTop)
{
    LerpPairs.Clear();
    VertexType lerpPair;

    lerpPair.x = SInt16(-SnappedHeight * 4);
    lerpPair.y = SInt16(-SnappedHeight * 4);
    LerpPairs.PushBack(lerpPair);

    int prev  = -32767;
    int top1  = lowerCaseTop;
    int top2  = upperCaseTop;
    int top1s = snapToPixel(top1 + unitsPerPixel, unitsPerPixel);
    int top2s = snapToPixel(top2 + unitsPerPixel, unitsPerPixel);
    int y, snapped;
    int minCoord = (dir == FitX) ? MinX : MinY;
    int minDist = unitsPerPixel + 1;
    UByte event;

    unsigned i;

    for(i = 0; i < Events.GetSize(); ++i)
    {
        y = int(i) + minCoord;
        event = Events[i];

        if(y <= middle || dir == FitX)
        {
            if(event & DirCW)
            {
                if(y > prev + minDist)
                {
                    snapped = snapToPixel(y + unitsPerPixel / 2 + 1, unitsPerPixel);
                    if(LerpPairs.Back().y != snapped)
                    {
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)snapped;
                        LerpPairs.PushBack(lerpPair);
                    }
                    prev = y;
                }
            }
        }
        else
        {
            if(event & DirCCW)
            {
                bool done = false;
                if(top2)
                {
                    if(y >= top2 && y < top2 + minDist)
                    {
                        if(y <= prev + minDist ||
                           LerpPairs.Back().y + unitsPerPixel >= top2s)
                        {
                            LerpPairs.PopBack();
                        }
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)top2s;
                        LerpPairs.PushBack(lerpPair);
                        prev = y;
                        done = true;
                    }
                    else
                    if(y >= top1 && y < top1 + minDist)
                    {
                        if(y <= prev + minDist ||
                           LerpPairs.Back().y + unitsPerPixel >= top1s)
                        {
                            LerpPairs.PopBack();
                        }
                        lerpPair.x = (SInt16)y;
                        lerpPair.y = (SInt16)top1s;
                        LerpPairs.PushBack(lerpPair);
                        prev = y;
                        done = true;
                    }
                }
                if(!done)
                {
                    snapped = snapToPixel(y + unitsPerPixel, unitsPerPixel);
                    if(y <= prev + minDist ||
                       LerpPairs.Back().y + unitsPerPixel >= snapped)
                    {
                        LerpPairs.PopBack();
                    }
                    lerpPair.x = (SInt16)y;
                    lerpPair.y = (SInt16)snapped;
                    LerpPairs.PushBack(lerpPair);
                    prev = y;
                }
            }
        }
    }

    lerpPair.x = SInt16(SnappedHeight * 4);
    lerpPair.y = SInt16(SnappedHeight * 4);
    LerpPairs.PushBack(lerpPair);

    ArrayUnsafe<SInt16>& ramp = (dir == FitX) ? LerpRampX : LerpRampY;
    ramp.Resize(Events.GetSize());

    VertexType v1 = LerpPairs[0];
    VertexType v2 = LerpPairs[1];
    unsigned topIdx = 2;
    for(i = 0; i < Events.GetSize(); ++i)
    {
        y = int(i) + minCoord;
        if(y >= v2.x && topIdx < LerpPairs.GetSize())
        {
            v1 = v2;
            v2 = LerpPairs[topIdx++];
        }
        ramp[i] = SInt16(v1.y + (y - v1.x) * (v2.y - v1.y) / (v2.x - v1.x) - minCoord);
    }
}

}}
}   // namespace ns_Scaleform_Render_GlyphFitter_computeLerpRamp

// @f4 0x142477540  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_ContourType {
struct ContourType
{
    uint64_t unknown000;
};

struct Scaleform_Render_ArrayPaged
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    ContourType** Pages;
};

void Scaleform_Render_ArrayPaged_allocPage_ContourType(Scaleform_Render_ArrayPaged* object, uint64_t blockIndex);

ContourType* Scaleform_Render_ArrayPaged_dataPtr_ContourType(Scaleform_Render_ArrayPaged* object)
{
    uint64_t blockIndex = object->Size >> 2;
    if (blockIndex >= object->NumPages)
    {
        Scaleform_Render_ArrayPaged_allocPage_ContourType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->Size & 3;
    ContourType* block = object->Pages[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_ContourType

// @f4 0x142477580  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_GlyphFitter_VertexType {
struct VertexType
{
    uint32_t unknown000;
};

struct Scaleform_Render_ArrayPaged
{
    uint8_t unknown000[0x8];
    uint64_t Size;
    uint64_t NumPages;
    uint8_t unknown018[0x8];
    VertexType** Pages;
};

void Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(Scaleform_Render_ArrayPaged* object, uint64_t blockIndex);

VertexType* Scaleform_Render_ArrayPaged_dataPtr_GlyphFitter_VertexType(Scaleform_Render_ArrayPaged* object)
{
    uint64_t blockIndex = object->Size >> 4;
    if (blockIndex >= object->NumPages)
    {
        Scaleform_Render_ArrayPaged_allocPage_GlyphFitter_VertexType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->Size & 0xf;
    VertexType* block = object->Pages[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_GlyphFitter_VertexType

// @f4 0x1424775c0  Scaleform/render/Render_GlyphFitter.cpp:156
namespace ns_Scaleform_Render_GlyphFitter_detectEvents {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphFitter.cpp, GlyphFitter::detectEvents
// src: PC_PDB_2019 0x1424775c0

extern "C" void* memset(void*, int, size_t);

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T> class ArrayUnsafe
{
public:
    void Resize(UPInt size);

    void Zero()
    {
        memset(Array, 0, sizeof(T) * Size);
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

class TessBase
{
    char padBase[8];
};

class GlyphFitter : public TessBase
{
public:
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };

    enum FitDir
    {
        FitX = 1,
        FitY = 2
    };

    struct VertexType
    {
        SInt16 x,y;
    };

    struct ContourType
    {
        unsigned StartVertex;
        unsigned NumVertices;
    };

    void detectEvents(FitDir dir);

private:
    char                            pad0[48];
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    char                            pad1[88];
    SInt16                          MinX, MinY, MaxX, MaxY;
    DirType                         Direction;
};

void GlyphFitter::detectEvents(FitDir dir)
{
    unsigned i, j;
    int idx;
    int minCoord = (dir == FitX) ? MinX : MinY;

    Events.Resize((dir == FitX) ? MaxX - MinX + 1 : MaxY - MinY + 1);
    Events.Zero();

    for(i = 0; i < (unsigned)Contours.GetSize(); ++i)
    {
        const ContourType& c = Contours[i];
        if(c.NumVertices > 2)
        {
            Events[0] = DirCW | DirCCW;

            for(j = 0; j < c.NumVertices; ++j)
            {
                unsigned i1 = j;
                unsigned i2 = (j + 1) % c.NumVertices;
                unsigned i3 = (j + 2) % c.NumVertices;
                VertexType v1 = Vertices[c.StartVertex + i1];
                VertexType v2 = Vertices[c.StartVertex + i2];
                VertexType v3 = Vertices[c.StartVertex + i3];

                if(dir == FitX)
                {
                    SInt16 t;
                    t = v1.x; v1.x = -v1.y; v1.y = t;
                    t = v2.x; v1.x = -v2.y; v2.y = t;
                    t = v3.x; v1.x = -v3.y; v3.y = t;
                }

                bool done = false;
                if((v1.y >= v2.y && v3.y >= v2.y) ||
                   (v1.y <= v2.y && v3.y <= v2.y))
                {
                    idx = v2.y - minCoord;
                    if(v1.x <= v2.x && v2.x <= v3.x)
                    {
                        Events[idx] |= (Direction == DirCW)? DirCCW: DirCW;
                        done = true;
                    }
                    if(v1.x >= v2.x && v2.x >= v3.x)
                    {
                        Events[idx] |= (Direction == DirCW)? DirCW: DirCCW;
                        done = true;
                    }
                }

                if(!done)
                {
                    if(v1.y == v2.y)
                    {
                        idx = v2.y - minCoord;
                        if(v1.x < v2.x)
                            Events[idx] |= (Direction == DirCW)? DirCCW: DirCW;

                        if(v1.x > v2.x)
                            Events[idx] |= (Direction == DirCW)? DirCW: DirCCW;
                    }
                }
            }
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_GlyphFitter_detectEvents

// @f4 0x142477830  Scaleform/render/Render_GlyphFitter.cpp:92
namespace ns_Scaleform_Render_GlyphFitter_removeDuplicateClosures {
// src: PC_PDB_2019 0x142477830
// Drops the closing vertex of a contour whose first and last vertex coincide.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
namespace Render
{
    class TessBase
    {
    public:
        virtual ~TessBase();
    };

    class LinearHeap
    {
    private:
        char m_data[0x28];
    };

    struct ContourType
    {
        unsigned int StartVertex;
        unsigned int NumVertices;
    };

    struct VertexType
    {
        short x;
        short y;
    };

    class ContourArray
    {
    public:
        ContourType& operator[](UPInt i) const
        {
            return *(ContourType*)((char*)Pages[i >> 2] + (i & 3) * sizeof(ContourType));
        }
        UPInt GetSize() const { return Size; }
    private:
        char m_pad0[8];
        UPInt Size;
        char m_pad1[0x10];
        void** Pages;
    };

    class VertexArray
    {
    public:
        VertexType& operator[](UPInt i) const
        {
            return *(VertexType*)((char*)Pages[i >> 4] + (i & 15) * sizeof(VertexType));
        }
    private:
        char m_pad0[8];
        UPInt Size;
        char m_pad1[0x10];
        void** Pages;
    };

    class GlyphFitter : public TessBase
    {
    public:
        void removeDuplicateClosures(void);
    private:
        int NominalFontHeight;
        LinearHeap LHeap;
        ContourArray Contours;
        VertexArray Vertices;
    };

    void GlyphFitter::removeDuplicateClosures(void)
    {
        for (unsigned int i = 0; i < Contours.GetSize(); ++i)
        {
            ContourType& kContour = Contours[i];
            if (kContour.NumVertices > 2)
            {
                VertexType& kFirst = Vertices[kContour.StartVertex];
                VertexType& kLast = Vertices[kContour.StartVertex + kContour.NumVertices - 1];
                if (kFirst.x == kLast.x && kFirst.y == kLast.y)
                    --kContour.NumVertices;
            }
        }
    }
}
}
}   // namespace ns_Scaleform_Render_GlyphFitter_removeDuplicateClosures
