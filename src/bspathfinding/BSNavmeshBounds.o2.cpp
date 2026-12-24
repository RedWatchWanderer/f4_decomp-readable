// Functions of bspathfinding/BSNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>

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
extern void *ScrapHeap_Allocate_u_int64_u_int64(Heap *, unsigned __int64, unsigned);

void BSCompressedNavmeshBounds_ToBSNavmeshBounds(const PackedMesh *packed, Mesh *mesh) {
  mesh->minimum = packed->minimum;
  mesh->maximum = packed->maximum;
  mesh->triangleCount = packed->triangleCount;
  if (packed->triangleCount > 0) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    mesh->triangles = static_cast<Triangle *>(
        ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer),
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
        ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer),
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
class ScrapHeap { public: void* ScrapHeap_Allocate_u_int64_u_int64(size_t, unsigned); };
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
    apBounds->pVertices = static_cast<NiPoint3*>(vertexMgr.GetThreadScrapHeap()->ScrapHeap_Allocate_u_int64_u_int64(vertexCount * sizeof(NiPoint3), 8));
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
        triangleMgr.GetThreadScrapHeap()->ScrapHeap_Allocate_u_int64_u_int64(triangleCount * sizeof(BSNavmeshBounds::NavMeshBoundsTriangle), 8));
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
