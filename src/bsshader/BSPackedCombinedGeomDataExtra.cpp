// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include <string.h>
#include <stddef.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>

// @f4 0x142843080
namespace ns_BSPackedCombinedGeomDataExtra_LinkObject {
class NiStream;

class BSPackedCombinedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedGeomDataExtra::LinkObject(NiStream& stream)
{
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_LinkObject

// @f4 0x142843090
namespace ns_BSPackedCombinedGeomDataExtra_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSPackedCombinedGeomDataExtra_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_RegisterStreamables

// @f4 0x1428430a0
namespace ns_BSPackedCombinedGeomDataExtra_SaveBinary {
// src: PC_PDB_2019 0x1428430a0
class NiBinaryStream {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual unsigned __int64 Write(const void* p, unsigned __int64 n);
    unsigned __int64 m_pos;
};
class NiStream {
public:
    char pad[0x3a0];
    NiBinaryStream* m_pkFile;
};
class NiExtraData {
public:
    virtual void e0();
    void SaveBinary(NiStream& arStream);
    char pad[0x10];
};
class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    virtual void SaveBinary(NiStream& arStream);
    char mapA[0x30];
    char mapB[0x30];
    char arr[0x10];
    unsigned int arrSize;
    unsigned int padA;
    unsigned __int64 f90;
    unsigned int f98, f9c, fa0, fa4;
};
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_989cd099(void* map, void* closure);

__forceinline static void StreamWrite(NiStream& s, const void* p, unsigned __int64 n)
{
    NiBinaryStream* f = s.m_pkFile;
    f->m_pos += f->Write(p, n);
}

struct SaveClosure {
    BSPackedCombinedGeomDataExtra* self;
    NiStream** ps;
};

void BSPackedCombinedGeomDataExtra::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    StreamWrite(arStream, &f90, 8);
    StreamWrite(arStream, &f98, 4);
    StreamWrite(arStream, &f9c, 4);
    StreamWrite(arStream, &fa0, 4);
    StreamWrite(arStream, &fa4, 4);
    union { unsigned int count; NiStream* ps; } slot;
    slot.count = arrSize;
    StreamWrite(arStream, &slot.count, 4);
    slot.ps = &arStream;
    SaveClosure c;
    c.self = this;
    c.ps = &slot.ps;
    BSTScatterTableBase_ForEachImpl_lambda_989cd099(&mapB[8], &c);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_SaveBinary

// @f4 0x1428431c0
namespace ns_BSPackedCombinedGeomDataExtra_IsEqual {
class BSPackedCombinedGeomDataExtra;

bool BSPackedCombinedGeomDataExtra_IsEqual(const BSPackedCombinedGeomDataExtra*)
{
    return false;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_IsEqual

// @f4 0x1428431d0
namespace ns_BSPackedCombinedGeomDataExtra_CreateObject {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern int MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void* MemoryManager_Allocate(void* a, unsigned long b, unsigned long c, unsigned long d);
    void* BSPackedCombinedGeomDataExtra_ctor(void* a);
}

// Thread-local guard slot (TLS template offset 0x9c0).
// src: reasoned name - guards a resource-manager lookup with a thread-local value.
extern "C" __declspec(thread) int etMemContextS_2;

struct Guard {
    int value;
    __forceinline Guard(int v) : value(etMemContextS_2) { etMemContextS_2 = v; }
    __forceinline ~Guard() { etMemContextS_2 = value; }
};

void* BSPackedCombinedGeomDataExtra_CreateObject()
{
    Guard oldGuard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, 0);
    if (block) {
        void* r = BSPackedCombinedGeomDataExtra_ctor(block);
        return r;
    }
    return 0;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_CreateObject

// @f4 0x142843260
namespace ns_BSPackedCombinedGeomDataExtra_dtor {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

static __forceinline void MemoryFree(void *apMem) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), apMem, false);
}

namespace BSStaticTriShapeDB {
struct CpuBuffer;
void DecRef(CpuBuffer *apShape) throw();
}
namespace BSGraphics {
class TriShape;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
  void Deallocate() throw();
  void *data;
  unsigned int capacity;
};
extern void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase *self) throw();

struct CombinedElementArray {
  BSTAlignedHeapArrayAllocatorBase allocator;
  BSTArrayBase base;
  ~CombinedElementArray() throw() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
  }
  static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
};

template <class Key> struct ScatterTable {
  struct Entry {
    Key key;
    unsigned int value;
    Entry *next;
  };
  unsigned int pad00;
  unsigned int capacity;
  unsigned int free;
  unsigned int good;
  Entry *sentinel;
  void *allocatorPad;
  Entry *entries;

  template <class F> __forceinline void Clear(F aFunctor) throw() {
    Entry *pEntry = entries;
    if (pEntry) {
      for (unsigned int n = capacity; n;) {
        --n;
        if (pEntry->next) {
          aFunctor(*pEntry);
          pEntry->next = 0;
        }
        ++pEntry;
      }
      MemoryFree(entries);
      capacity = 0;
      entries = 0;
    } else {
      capacity = 0;
    }
    free = 0;
    good = 0;
  }
};

extern void BSTScatterTableBase_dtor_BSMeshCombiner(ScatterTable<BSStaticTriShapeDB::CpuBuffer *> *self) throw();
extern void BSTScatterTableBase_dtor_BSMeshCombiner_2(ScatterTable<BSGraphics::TriShape *> *self) throw();

struct CpuBufferMap {
  void *hashPolicy;
  ScatterTable<BSStaticTriShapeDB::CpuBuffer *> table;
  ~CpuBufferMap() throw() { BSTScatterTableBase_dtor_BSMeshCombiner(&table); }
};
struct TriShapeMap {
  void *hashPolicy;
  ScatterTable<BSGraphics::TriShape *> table;
  ~TriShapeMap() throw() { BSTScatterTableBase_dtor_BSMeshCombiner_2(&table); }
};

class TriShapeOwner {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void ReleaseTriShape(BSGraphics::TriShape *apShape) throw();
};
extern TriShapeOwner *IRendererResourceManager_pInstance;

class NiExtraData {
public:
  virtual ~NiExtraData();
  char extraData[0x10];
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
  struct ShapeData {
    CombinedElementArray *pElements;
    unsigned int data[8];
  };
  struct ShapeDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ShapeData &operator[](unsigned int i) const throw() {
      return static_cast<ShapeData *>(allocator.data)[i];
    }
    ~ShapeDataArray() throw() {
      if (allocator.data) {
        allocator.Deallocate();
        base.size = 0;
      }
      BSTArrayBase_dtor(&base);
      BSTArrayHeapAllocator_dtor(&allocator);
    }
  };

  virtual ~BSPackedCombinedGeomDataExtra();

  CpuBufferMap DataMap;
  TriShapeMap SrcDataMap;
  ShapeDataArray ShapeDataA;
  unsigned __int64 uiVertexDesc;
  unsigned int uiTotalVerts;
  unsigned int uiTotalPrims;
  float fExtraLeafAnimDatas[2];
  bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142843260
BSPackedCombinedGeomDataExtra::~BSPackedCombinedGeomDataExtra() {
  DataMap.table.Clear(
      [this](ScatterTable<BSStaticTriShapeDB::CpuBuffer *>::Entry &arEntry) {
        unsigned int uiIndex = arEntry.value;
        if (bOwnShapeData)
          BSStaticTriShapeDB::DecRef(arEntry.key);
        delete ShapeDataA[uiIndex].pElements;
      });
  SrcDataMap.table.Clear(
      [this](ScatterTable<BSGraphics::TriShape *>::Entry &arEntry) {
        if (bOwnShapeData)
          IRendererResourceManager_pInstance->ReleaseTriShape(arEntry.key);
      });
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_dtor

// @f4 0x142845520
namespace ns_BSPackedCombinedGeomDataExtra_ShouldUseMergeInstancing {
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
private:
    const T* current;
};

class BSPackedCombinedGeomDataExtra {
public:
    struct ShapeData {
        struct InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {};
        InstanceArray* instances;
        unsigned int triangleCounts[3];
        unsigned int indexOffsets[3];
        unsigned int vertexCount;
    };
    struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
        typedef BSTArrayConstIterator<ShapeData> Iterator;
        Iterator begin() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data));
        }
        Iterator end() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data) + size);
        }
    };

    bool ShouldUseMergeInstancing() const;
};

// src: PC_PDB_2019 0x142845520
bool BSPackedCombinedGeomDataExtra::ShouldUseMergeInstancing() const
{
    const char* extra = reinterpret_cast<const char*>(this);
    const unsigned int vertexCount = *reinterpret_cast<const unsigned int*>(extra + 0x98);
    const unsigned int triangleCount = *reinterpret_cast<const unsigned int*>(extra + 0x9c);
    if (vertexCount < 64 || triangleCount < 96)
        return false;

    const ShapeArray& shapes = *reinterpret_cast<const ShapeArray*>(extra + 0x78);
    for (const ShapeData& shape : shapes) {
        if (shape.instances->size > 1)
            return true;
    }
    return false;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ShouldUseMergeInstancing

// @f4 0x142845580
namespace ns_BSPackedCombinedGeomDataExtra_CountShapes {
struct ShapeSrc
{
    char pad00[0x10];
    uint32_t uiCount;
};

struct ShapeData
{
    ShapeSrc* pShape;
    uint32_t uiNum[3];
    char pad14[0x14];
};

struct ShapeArray
{
    ShapeData* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    struct iterator
    {
        ShapeData* p;
        iterator(ShapeData* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        const ShapeData& operator*() const { return *p; }
    };
    iterator begin() const { return iterator(!size ? 0 : data); }
    iterator end() const { return iterator(!size ? 0 : data + size); }
};

class BSPackedCombinedGeomDataExtra
{
public:
    unsigned int CountShapes() const;

    char pad00[0x78];
    ShapeArray ShapeDataA;
};

// src: PC_PDB_2019 0x142845580
unsigned int BSPackedCombinedGeomDataExtra::CountShapes() const
{
    unsigned int uiCount = 0;
    for (unsigned int i = 0; i < 3; ++i)
    {
        for (const ShapeData& d : ShapeDataA)
        {
            if (d.uiNum[i] > 0)
                uiCount += d.pShape->uiCount;
        }
    }
    return uiCount;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_CountShapes

// @f4 0x142845600
namespace ns_BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment {
struct ShapeSource {
    char pad[16];
    unsigned int uiIndexCount;
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    struct ShapeData {
        ShapeSource* pSource;
        unsigned int uiIndexCounts[3];
        char pad[20];
    };

    template <class T>
    struct Array {
        T* pData;
        unsigned int uiCapacity;
        unsigned int uiPad;
        unsigned int uiSize;
        struct const_iterator {
            const T* p;
            const_iterator(const T* ap) : p(ap) {}
            const T& operator*() const { return *p; }
            const_iterator& operator++() { ++p; return *this; }
            bool operator!=(const const_iterator& r) const { return p != r.p; }
        };
        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
    };

    unsigned int CalculateBestIndexAlignment() const;

    char DataMap[48];
    char SrcDataMap[48];
    Array<ShapeData> ShapeDataA;
    unsigned __int64 uiVertexDesc;
    unsigned int uiTotalVerts;
    unsigned int uiTotalPrims;
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142845600
unsigned int BSPackedCombinedGeomDataExtra::CalculateBestIndexAlignment() const
{
    unsigned int uiTotalWeight = 0;
    unsigned int uiWeightedAlign = 0;
    unsigned int uiMinAlign = 16;

    for (unsigned int uiLOD = 0; uiLOD < 3; ++uiLOD) {
        for (const ShapeData& kData : ShapeDataA) {
            unsigned int uiCount = kData.uiIndexCounts[uiLOD];
            if (uiCount) {
                unsigned int uiWeight = kData.pSource->uiIndexCount;
                uiTotalWeight += uiWeight;
                // Pick the largest alignment that pads no more than the minimum one does.
                unsigned int uiBaseWaste = ((uiCount - 1) / uiMinAlign + 1) * uiMinAlign - uiCount;
                unsigned int uiAlign = uiMinAlign;
                do {
                    uiAlign *= 2;
                } while (((uiCount - 1) / uiAlign + 1) * uiAlign - uiCount <= uiBaseWaste);
                uiWeightedAlign += (uiAlign / 2) * uiWeight;
            }
        }
    }

    unsigned int uiAverage = uiWeightedAlign / uiTotalWeight;
    unsigned int uiResult = uiMinAlign;
    if (uiAverage > uiResult) {
        do {
            uiResult *= 2;
        } while (uiResult < uiAverage);
    }
    if (uiResult < 32 && uiTotalPrims > 0x800)
        uiResult = 32;
    return uiResult;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_CalculateBestIndexAlignment

// @f4 0x142845720
namespace ns_BSPackedSharedGeometryBuilder_ctor_BSSystemFile_BSResource_ID_bool {
extern "C" void BSStaticTriShapeDB_Builder_ctor_BSResource_ID_bool(void* self, void* a2, uint8_t a3);
extern "C" void BSSystemFile_ctor_BSSystemFile_Win32_2(void* self, void* a2);
extern "C" void* BSPackedSharedGeometryBuilder_vftable;

extern "C" void* BSPackedSharedGeometryBuilder_ctor_BSSystemFile_BSResource_ID_bool(void* self, void* a2, void* a3, uint8_t a4)
{
    BSStaticTriShapeDB_Builder_ctor_BSResource_ID_bool(self, a3, a4);
    *(void**)self = &BSPackedSharedGeometryBuilder_vftable;
    BSSystemFile_ctor_BSSystemFile_Win32_2(reinterpret_cast<uint8_t*>(self) + 0x90, a2);
    return self;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_ctor_BSSystemFile_BSResource_ID_bool

// @f4 0x142845770
namespace ns_BSPackedSharedGeometryBuilder_ctor_BSResource_ID_BSSystemFile_bool {
struct Member90
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x88];
	Member90 k90;
};
void BSStaticTriShapeDB_Builder_ctor_BSResource_ID_BSSystemFile_bool(Object* apThis);
extern void* BSPackedSharedGeometryBuilder_vftable[];
void BSSystemFile_ctor_void(void* apThis);

Object* BSPackedSharedGeometryBuilder_ctor_BSResource_ID_BSSystemFile_bool(Object* apThis)
{
	BSStaticTriShapeDB_Builder_ctor_BSResource_ID_BSSystemFile_bool(apThis);
	apThis->pVtable = BSPackedSharedGeometryBuilder_vftable;
	BSSystemFile_ctor_void(&apThis->k90);
	return apThis;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_ctor_BSResource_ID_BSSystemFile_bool

// @f4 0x1428457b0
namespace ns_BSPackedSharedGeometryBuilder_dtor {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
  void *file;
};
extern int BSSystemFile_DoWrite(BSSystemFile *, const void *, FilePosition, FilePosition &);
extern void BSSystemFile_dtor(BSSystemFile *);
extern const void *BSPackedSharedGeometryBuilder_vftable[];
struct PackedGeometry {
  void *source;
  unsigned header[5];
  unsigned allocationSize;
  unsigned dataSize;
  unsigned vertexFormat;
  unsigned char data[1];
};
struct GeometryPage {
  PackedGeometry *entries[1024];
  GeometryPage *next;
};
struct GeometryCursor {
  PackedGeometry **entry;
  GeometryPage *page;
  GeometryCursor(PackedGeometry **p, GeometryPage *owner) : entry(p), page(owner) {}
  void advance() {
    ++entry;
    if (entry >= page->entries + 1024) {
      page = page->next;
      if (page) entry = page->entries;
    }
  }
};
struct BSPackedSharedGeometryBuilder {
  const void **methods;
  GeometryPage *firstPage;
  void *pageAllocator;
  GeometryPage *lastPage;
  void *pageStorage;
  PackedGeometry **last;
  PackedGeometry **first;
  unsigned count;
  char builderState[0x4d];
  bool skipWrite;
  BSSystemFile output;
  PackedGeometry **endEntry() const {
    PackedGeometry **cursor = last;
    if (lastPage && cursor >= lastPage->entries + 1024 && lastPage->next)
      cursor = lastPage->next->entries;
    return cursor;
  }
  GeometryCursor begin() const {
    return first == last ? GeometryCursor(endEntry(), 0) : GeometryCursor(firstPage ? first : 0, firstPage);
  }
  void write(const void *data, FilePosition size, FilePosition &written) {
    int result = BSSystemFile_DoWrite(&output, data, size, written);
    output.setStatus(result);
  }
};
extern void BSStaticTriShapeDB_Builder_dtor(BSPackedSharedGeometryBuilder *);
void BSPackedSharedGeometryBuilder_dtor(BSPackedSharedGeometryBuilder *builder) {
  builder->methods = BSPackedSharedGeometryBuilder_vftable;
  if (!builder->skipWrite) {
    struct FileHeader { unsigned signature, count; };
    FileHeader header = {0x67737062, builder->count};
    FilePosition written = 0;
    builder->write(&header, sizeof(header), written);
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      builder->write((*it.entry)->header, sizeof((*it.entry)->header), written);
    }
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      PackedGeometry *geometry = *it.entry;
      builder->write(geometry->data, geometry->dataSize, written);
    }
  }
  BSSystemFile_dtor(&builder->output);
  BSStaticTriShapeDB_Builder_dtor(builder);
}
}   // namespace ns_BSPackedSharedGeometryBuilder_dtor

// @f4 0x1428459f0
namespace ns_BSPackedSharedGeometryBuilder_Build {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Slot
{
    void* value;

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
};

struct Source
{
    char pad00[0x50];
    char sub50[0x38];
    uint32_t count;             // 0x88
    char pad8c[0xb0 - 0x8c];
    Slot* slots;      // 0xb0
};

struct Capture
{
    Source* source;
    struct Capture* self;
    void* owner;
    uint8_t* failed;
    Source* source2;
    int* counter;
};

class Owner
{
public:
    char pad00[0xa0];
    bool ok;                    // 0xa0

    void BSPackedSharedGeometryBuilder_Build(Source* src);
};

void BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(void* sub, Capture* capture);

void Owner::BSPackedSharedGeometryBuilder_Build(Source* src)
{
    src->slots = new Slot[src->count];
    int counter = 0;
    uint8_t failed = 0;
    Capture capture;
    capture.failed = &failed;
    capture.counter = &counter;
    capture.owner = this;
    capture.source2 = src;
    capture.source = src;
    capture.self = (Capture*)&capture.owner;
    BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(src->sub50, &capture);
    ok = failed == 0;
}
}   // namespace ns_BSPackedSharedGeometryBuilder_Build

// @f4 0x142846200
namespace ns_BSPackedCombinedSharedGeomDataExtra_LinkObject {
class NiStream;

class BSPackedCombinedSharedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedSharedGeomDataExtra::LinkObject(NiStream& stream)
{
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_LinkObject

// @f4 0x142846210
namespace ns_BSPackedCombinedSharedGeomDataExtra_RegisterStreamables {
void NiExtraData_RegisterStreamables();

void BSPackedCombinedSharedGeomDataExtra_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_RegisterStreamables

// @f4 0x142846220
namespace ns_BSPackedCombinedSharedGeomDataExtra_SaveBinary {
typedef uint64_t (*vt_t)(int64_t, void*, uint64_t);

void NiExtraData_SaveBinary();
void BSTScatterTableBase_ForEachImpl_lambda_113c176a(void*, void*);

void BSPackedCombinedSharedGeomDataExtra_SaveBinary(int64_t a1, int64_t a2)
{
    struct Inner { void* a; void* b; };
    struct Outer { void* a; Inner* p; };
    int64_t* pl1;
    int64_t l2;
    int count;
    Inner inner;
    Outer outer;

    NiExtraData_SaveBinary();
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x90), 8));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(0x3a0 + a2);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x98), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x9c), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0xa0), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0xa4), 4));
    pl1[1] = pl1[1] + l2;
    count = *(int32_t*)(a1 + 0x88);
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, &count, 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    uint32_t n = *(uint32_t*)(a1 + 0x88);
    void* buf = *(void**)(a1 + 0xb0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, buf, n * 8));
    pl1[1] = pl1[1] + l2;
    inner.a = (void*)a1;
    inner.b = (void*)a2;
    outer.a = (void*)a1;
    outer.p = &inner;
    BSTScatterTableBase_ForEachImpl_lambda_113c176a((void*)(a1 + 0x50), &outer);
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_SaveBinary

// @f4 0x142846370
namespace ns_BSPackedCombinedSharedGeomDataExtra_IsEqual {
class BSPackedCombinedSharedGeomDataExtra;

bool BSPackedCombinedSharedGeomDataExtra_IsEqual(const BSPackedCombinedSharedGeomDataExtra*)
{
    return false;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_IsEqual

// @f4 0x142846440
namespace ns_BSPackedCombinedSharedGeomDataExtra_ctor {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 uiValue;
};
extern void* BSPackedCombinedSharedGeomDataExtra_vftable[];
void BSPackedCombinedGeomDataExtra_ctor(Object* apThis);

Object* BSPackedCombinedSharedGeomDataExtra_ctor(Object* apThis)
{
	BSPackedCombinedGeomDataExtra_ctor(apThis);
	apThis->pVtable = BSPackedCombinedSharedGeomDataExtra_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_ctor

// @f4 0x142846480
namespace ns_BSPackedCombinedSharedGeomDataExtra_dtor {
extern "C" void* BSPackedCombinedSharedGeomDataExtra_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSPackedCombinedGeomDataExtra_dtor(void* self);

struct BSPackedCombinedSharedGeomDataExtra {
    void* vtable;
    uint8_t unk08[0xa8];
    void* ptr0b0;
};

extern "C" void BSPackedCombinedSharedGeomDataExtra_dtor(BSPackedCombinedSharedGeomDataExtra* self)
{
    void* p = self->ptr0b0;
    self->vtable = &BSPackedCombinedSharedGeomDataExtra_vftable;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    BSPackedCombinedGeomDataExtra_dtor(self);
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_dtor

// @f4 0x142846500
namespace ns_lambda_39f59bf9_operator_call {
extern "C" void BSStaticTriShapeDB_DecRef(void* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x78];
    void** unk78;
};

struct Entry {
    void* unk00;
    uint8_t unk08[8];
    uint32_t unk10;
};

extern "C" int lambda_39f59bf9_operator_call(Cls* self, void* a2, uint32_t index)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(vtbl) + 0xa8) != 0) {
        BSStaticTriShapeDB_DecRef(a2);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    uint64_t idx = static_cast<uint64_t>(index) * 5;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(vtbl2) + 0x78);
    Entry* entry = reinterpret_cast<Entry*>(table[idx]);
    if (entry != nullptr) {
        if (entry->unk00 != nullptr) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(entry);
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTAlignedHeapArrayAllocatorBase_dtor(entry);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
    return 1;
}
}   // namespace ns_lambda_39f59bf9_operator_call

// @f4 0x1428465c0
namespace ns_lambda_ac2aa2e0_operator_call {
class Service {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Notify();  // slot 7
};
extern Service* IRendererResourceManager_pInstance;
struct Object {
    char pad00[0xa8];
    bool active;  // A8
};

// Calls slot 7 of the service at 0x145c08f08 when the object is active; answers 1.
uint32_t lambda_ac2aa2e0_operator_call(Object** holder)
{
    if ((*holder)->active) {
        IRendererResourceManager_pInstance->Notify();
    }
    return 1;
}
}   // namespace ns_lambda_ac2aa2e0_operator_call

// @f4 0x142846660
namespace ns_UpdatePropertyMaterialForColor {
struct Data {
    char pad00[0x30];
    int32_t state;   // 30
    char pad34[0x84];
    float weight;    // B8
};
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual int Kind();  // slot 54
    char pad08[0x50];
    Data* data;  // 58
};
void BSShaderProperty_SetMaterial(Object* object, Data* data, bool flag);

// For kind 8: runs BSShaderProperty_SetMaterial when the data's state is 0, then sets its weight to 1.
void UpdatePropertyMaterialForColor(Object* object)
{
    if (object->Kind() == 8) {
        if (object->data->state == 0) {
            BSShaderProperty_SetMaterial(object, object->data, true);
        }
        object->data->weight = 1.0f;
    }
}
}   // namespace ns_UpdatePropertyMaterialForColor

// @f4 0x142846710
namespace ns_lambda_5b59a855_operator_call {
struct MeshStreams {
  const unsigned char *vertices;
  const unsigned short *indices;
};
struct MeshKey {
  const MeshStreams *source;
  unsigned short offset;
};
struct MeshIndexNode {
  MeshKey keys[4];
  MeshIndexNode *children[5];
  int used;
};
struct MeshInsertResult {
  MeshKey key;
  MeshIndexNode *right;
};
struct MeshInsertCount {
  unsigned short *base;
  int count;
};
struct MeshIndex;
extern MeshIndexNode *BSTObjectArenaScrapAlloc_Allocate(MeshIndex *, unsigned);
extern bool BSTBTreePolicy_InsertEntry_BSMeshCombiner_2(MeshIndex *, MeshIndexNode *, int &,
                          MeshInsertResult &, const MeshStreams *const &,
                          const unsigned short *, MeshInsertCount &, bool);
struct MeshIndex {
  void *allocator;
  int size, capacity;
  MeshIndexNode *root;
  MeshIndexNode *freeList;
  MeshIndexNode *allocate() {
    MeshIndexNode *node = freeList;
    if (node)
      freeList = node->children[0];
    else {
      node = BSTObjectArenaScrapAlloc_Allocate(this, 128);
      capacity += 4;
    }
    return node;
  }
};
struct MeshInstances {
  char metadata[0x10];
  unsigned count;
};
struct MeshPart {
  MeshInstances *instances;
  unsigned triangleCount[3], startIndex[3], vertexCount;
};
struct MeshOutput {
  const unsigned *level;
  MeshIndex *index;
  unsigned short *vertexBase;
  unsigned *sourceStride, *destStride;
  bool *interleaved;
  unsigned char **vertexOutput;
  unsigned *attributeOffset;
  unsigned *indexCount;
  unsigned short **indexOutput;
};
unsigned lambda_5b59a855_operator_call(const MeshOutput &out, const MeshStreams *source,
                       const MeshPart &part) {
  if (part.triangleCount[*out.level] > 0) {
    unsigned short base = 0;
    const unsigned char *vertices = source->vertices;
    const unsigned short *indices = source->indices;
    bool added;
    {
      const MeshStreams *key = source;
      const unsigned short *value = out.vertexBase;
      MeshIndex &index = *out.index;
      if (!index.root) {
        MeshIndexNode *node = index.allocate();
        node->used = 0;
        index.root = node;
        node->children[0] = 0;
      }
      MeshIndexNode *old = index.root;
      int split;
      MeshInsertResult result;
      MeshInsertCount count;
      result.key.source = 0;
      result.key.offset = 0;
      result.right = 0;
      split = 0;
      count.base = &base;
      count.count = 1;
      added =
          BSTBTreePolicy_InsertEntry_BSMeshCombiner_2(&index, old, split, result, key, value, count, true);
      if (split) {
        MeshIndexNode *node = index.allocate();
        node->used = 1;
        node->children[0] = old;
        node->keys[0].source = result.key.source;
        node->keys[0].offset = result.key.offset;
        node->children[1] = result.right;
        index.root = node;
      }
      index.size += count.count;
    }
    bool reused = !added;
    if (!reused)
      base = *out.vertexBase;
    for (unsigned remaining = part.instances->count; remaining; --remaining) {
      unsigned n = part.vertexCount;
      if (!reused) {
        unsigned srcBytes = n * *out.sourceStride,
                 dstBytes = n * *out.destStride;
        if (*out.interleaved) {
          for (unsigned i = 0; i < n; ++i) {
            memcpy_s(*out.vertexOutput + (i * *out.destStride) +
                         *out.attributeOffset,
                     *out.sourceStride, vertices + i * *out.sourceStride,
                     *out.sourceStride);
          }
        } else {
          memcpy_s(*out.vertexOutput, srcBytes, vertices, srcBytes);
        }
        *out.vertexOutput += dstBytes;
        *out.vertexBase += static_cast<unsigned short>(n);
      }
      unsigned count = part.triangleCount[*out.level] * 3;
      *out.indexCount += count;
      unsigned first = part.startIndex[*out.level];
      for (unsigned i = 0; i < count; ++i)
        (*out.indexOutput)[i] =
            static_cast<unsigned short>(indices[first + i] + base);
      *out.indexOutput += count;
      base += static_cast<unsigned short>(n);
    }
  }
  return 1;
}
}   // namespace ns_lambda_5b59a855_operator_call

// @f4 0x142846a60
namespace ns_lambda_53e3c4f4_operator_call {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiMatrix3 {
  float entry[3][4];
  NiPoint3 Rotate(const NiPoint3 &v) const {
    NiPoint3 r;
    r.x = v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0];
    r.y = v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1];
    r.z = v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2];
    return r;
  }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &b) {
    float r = b.radius;
    center = b.center;
    radius = r;
    return *this;
  }
};
struct CombinedElement {
  NiTransform transform;
  NiBound bound;
  float scale;
  char pad[12];
};
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
  CombinedElement *begin() const { return size == 0 ? 0 : (CombinedElement *)data; }
  CombinedElement *end() const {
    return size == 0 ? 0 : (CombinedElement *)data + size;
  }
};
struct Entry {
  ElementArray *elements;
  unsigned counts[6];
  unsigned vertexCount;
  unsigned pad;
};
struct Combined {
  char pad0[0x78];
  Entry *entries;
  char pad1[0x98 - 0x80];
  unsigned vertexTotal;
};
struct Container {
  char pad[0x180];
  char bounds[16];
};

extern void NiBound_Merge(NiBound *self, const NiBound *pBound);
extern unsigned int BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add(void *self, const NiBound &aValue);
extern void NiPoint3_TransformPoint(const NiPoint3 *self, const NiTransform &aTran,
                          NiPoint3 &aTransformedPoint);

struct FlagArray {
  void *pad;
  char *data;
};
struct Vec4 {
  float x, y, z, w;
};

struct lambda_53e3c4f4cda987fbc02499e096156eee {
  Combined *self;
  unsigned &base;
  FlagArray &done;
  bool &haveBound;
  NiBound &bound;
  Container *&container;
  NiPoint3 *&positions;
  unsigned &offset;
  NiPoint3 *&normals;
  bool &scaleAttr;
  Vec4 *&attr;
  unsigned operator()(void *__formal, unsigned aIndex) const;
};
// src: PC_PDB_2019 0x142846a60
unsigned lambda_53e3c4f4cda987fbc02499e096156eee::operator()(
    void *__formal, unsigned aIndex) const {
  Entry &entry = self->entries[aIndex];
  if (entry.counts[base] > 0 && !done.data[aIndex]) {
    unsigned count = entry.vertexCount;
    for (CombinedElement &element : *entry.elements) {
      CombinedElement *e = &element;
      if (haveBound) {
        NiBound_Merge(&bound, &e->bound);
      } else {
        bound = e->bound;
        haveBound = true;
      }
      if (container)
        BSTArray_NiBound_BSTAlignedHeapArrayAllocator_16_Allocator_Add(container->bounds, e->bound);
      float scale = e->scale;
      for (unsigned i = 0; i < count; ++i) {
        NiPoint3 p;
        NiPoint3_TransformPoint(&positions[offset + i], e->transform, p);
        positions[offset + i] = p;
        normals[offset + i] = e->transform.rotate.Rotate(normals[offset + i]);
        normals[self->vertexTotal + offset + i] =
            e->transform.rotate.Rotate(normals[self->vertexTotal + offset + i]);
        normals[offset + 2 * self->vertexTotal + i] =
            e->transform.rotate.Rotate(normals[offset + 2 * self->vertexTotal + i]);
        if (scaleAttr) {
          attr[offset + i].x *= scale;
          attr[offset + i].y *= scale;
          attr[offset + i].z *= scale;
        }
      }
      offset += count;
    }
    done.data[aIndex] = 1;
  }
  return 1;
}
}   // namespace ns_lambda_53e3c4f4_operator_call

// @f4 0x1428473d0
namespace ns_CreateNS_BSPackedCombinedGeomDataExtra_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPackedCombinedGeomDataExtra_CreateObject();

void CreateNS_BSPackedCombinedGeomDataExtra_Create(void)
{
    BSPackedCombinedGeomDataExtra_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPackedCombinedGeomDataExtra_Create

// @f4 0x1428473f0
namespace ns_lambda_af23bc16_operator_call {
struct NiBinaryStream {
  virtual ~NiBinaryStream();
  virtual bool good() const;
  virtual void seek(int);
  virtual size_t tell() const;
  virtual void info(void *);
  virtual size_t readBytes(void *, size_t);
  virtual size_t writeBytes(const void *, size_t);
  template <class T> void writeArray(const T *data, unsigned count) {
    write(data, static_cast<unsigned>(count * sizeof(T)));
  }
  size_t position;
  void write(const void *data, unsigned bytes) {
    position += writeBytes(data, bytes);
  }
};
struct NiStream {
  char streamState[0x3a0];
  NiBinaryStream *output;
};
struct GeometryWriter {
  NiStream *stream;
  template <class T> void write(const T &v) {
    stream->output->write(&v, sizeof(T));
  }
};
struct MeshTransform {
  float matrix[12], position[3], scale;
  void NiTransform_SaveBinary(NiStream *);
};
struct MeshBound {
  float center[3], radius;
  void NiBound_SaveBinary(NiStream *);
};
struct __declspec(align(16)) MeshPart {
  MeshTransform transform;
  MeshBound bound;
  unsigned id;
};
struct MeshParts : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  MeshPart *begin() const {
    return empty() ? 0 : static_cast<MeshPart *>(data);
  }
  MeshPart *end() const {
    return empty() ? 0 : static_cast<MeshPart *>(data) + size;
  }
};
struct MeshLevels {
  MeshParts *parts;
  unsigned triangles[3], offsets[3], vertexCount;
};
struct GeometryData {
  unsigned __int64 desc;
  unsigned stride() const { return unsigned((desc << 2) & 0x3c); }
};
struct MeshView {
  void *buffer;
  char resourceState[24];
  unsigned indexOffset;
  char *vertices;
  const unsigned short *indices;
  const unsigned short *indexData() const {
    return buffer ? reinterpret_cast<const unsigned short *>(vertices +
                                                             indexOffset)
                  : indices;
  }
};
struct GeometryBufferAccess {
  MeshView *BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(GeometryData *, bool);
  void BSGraphics_Renderer_ReleaseTriShapeDataAccess(MeshView *);
};
extern GeometryBufferAccess BSGraphics_gRenderer;
unsigned lambda_af23bc16_operator_call(GeometryWriter *writer, GeometryData *geometry,
                       const MeshLevels *levels) {
  unsigned total = 0;
  writer->write(levels->vertexCount);
  unsigned levelCount = 3;
  writer->write(levelCount);
  for (unsigned i = 0; i < 3; ++i) {
    writer->write(levels->triangles[i]);
    total += levels->triangles[i];
    writer->write(levels->offsets[i]);
  }
  unsigned parts = levels->parts->size;
  writer->write(parts);
  for (MeshPart &part : *levels->parts) {
    writer->write(part.id);
    part.transform.NiTransform_SaveBinary(writer->stream);
    part.bound.NiBound_SaveBinary(writer->stream);
  }
  writer->write(geometry->desc);
  unsigned vertexBytes = geometry->stride() * levels->vertexCount;
  unsigned indexBytes = total * 3 * sizeof(unsigned short);
  MeshView *view = BSGraphics_gRenderer.BSGraphics_Renderer_GetTriShapeDataAccess_BSGraphics_TriShape_bool(geometry, true);
  writer->stream->output->write(view->vertices, vertexBytes);
  writer->stream->output->writeArray(
      view->indexData(),
      static_cast<unsigned>(indexBytes / sizeof(unsigned short)));
  BSGraphics_gRenderer.BSGraphics_Renderer_ReleaseTriShapeDataAccess(view);
  return 1;
}
}   // namespace ns_lambda_af23bc16_operator_call

// @f4 0x142847650
namespace ns_lambda_ca936b57_operator_call {
struct Inner {
    uint8_t unknown000[0xb0];
    void** unknown0b0;
};

struct Object {
    void* unknown000;
    uint8_t* unknown008;
    Inner* unknown010;
    uint32_t* unknown018;
};

struct Request {
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint8_t unknown014[0xc];
    uint32_t unknown020;
};

bool BSStaticTriShapeDB_Builder_AddShape_BSGraphics_TriShape_u_int_u_int_BSStaticTriShapeDB_ShapeID(void* object, void* context, uint32_t value, uint32_t count, void** element);

bool lambda_ca936b57_operator_call(Object* object, void* context, const Request* request)
{
    uint32_t total = request->unknown010 + request->unknown00c + request->unknown008;
    *object->unknown008 = BSStaticTriShapeDB_Builder_AddShape_BSGraphics_TriShape_u_int_u_int_BSStaticTriShapeDB_ShapeID(object->unknown000, context, request->unknown020,
        total * 3, &object->unknown010->unknown0b0[*object->unknown018]);
    ++*object->unknown018;
    return *object->unknown008 != 0;
}
}   // namespace ns_lambda_ca936b57_operator_call

// @f4 0x1428476c0
namespace ns_CreateNS_BSPackedCombinedSharedGeomDataExtra_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPackedCombinedSharedGeomDataExtra_CreateObject();

void CreateNS_BSPackedCombinedSharedGeomDataExtra_Create(void)
{
    BSPackedCombinedSharedGeomDataExtra_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPackedCombinedSharedGeomDataExtra_Create

// @f4 0x1428476f0
namespace ns_lambda_77732676_operator_call {
struct OutputStream {
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual uint64_t Write(const void* source, uint64_t size);

    uint64_t bytesWritten;
};

struct SaveContext {
    uint64_t field_00;
    char field_08[0x398];
    OutputStream* stream;

    void Write(const void* source, uint64_t size) {
        OutputStream* output = stream;
        output->bytesWritten += output->Write(source, size);
    }
};

struct Owner {
    uint64_t field_00;
    SaveContext* context;
};

struct ElementTail {
    uint64_t field_00;
    uint64_t field_08;
};

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ElementTail tail;
    uint32_t value;
    uint32_t field_54;
    uint64_t field_58;
};

struct ElementArray {
    Element* data;
    uint32_t capacity;
    uint32_t field_0c;
    uint32_t size;

    bool empty() { return size == 0; }
    Element* begin() { return empty() ? 0 : data; }
    Element* end() { return empty() ? 0 : data + size; }
};

struct Record {
    ElementArray* elements;
    float first[3];
    float second[3];
    uint32_t field_20;
};

void NiTransform_SaveBinary(Element* element, SaveContext* context);
void NiBound_SaveBinary(ElementTail* tail, SaveContext* context);

// src: reasoned name (the PDB's <lambda_77732676595522dbe41a97ff2e1c5df2>::operator() in BSShader/BSPackedCombinedGeomDataExtra.cpp, which saves one combined-geometry record: level count, bounds axes, elements) 0x1428476f0
int SaveCombinedGeomRecord(Owner* owner, uint64_t* apData, Record* arData) {
    Record* r = arData;
    owner->context->Write(&r->field_20, 4);
    uint32_t uilevels = 3;
    owner->context->Write(&uilevels, 4);
    for (int i = 0; i != 3; ++i) {
        owner->context->Write(&r->first[i], 4);
        owner->context->Write(&r->second[i], 4);
    }
    uint32_t count = r->elements->size;
    owner->context->Write(&count, 4);
    ElementArray* elements = r->elements;
    Element* end = 0;
    Element* begin = end;
    uint64_t size = elements->size;
    if ((uint32_t)size != 0) {
        begin = elements->data;
        end = begin + size;
    }
    for (Element* element = begin; element != end; ++element) {
        owner->context->Write(&element->value, 4);
        NiTransform_SaveBinary(element, owner->context);
        NiBound_SaveBinary(&element->tail, owner->context);
    }
    uint64_t* h = apData;
    owner->context->Write(h, 8);
    return 1;
}
}   // namespace ns_lambda_77732676_operator_call

// @f4 0x1428478a0
namespace ns_lambda_b6ed31fc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b6ed31fc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b6ed31fc_operator_call

// @f4 0x142847920
namespace ns_lambda_2954bf3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2954bf3f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_2954bf3f_operator_call

// @f4 0x1428479b0
namespace ns_lambda_fe896b46_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_fe896b46_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_fe896b46_operator_call

// @f4 0x1428479d0
namespace ns_lambda_fe896b46_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_fe896b46_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_fe896b46_helper_func_cdecl

// @f4 0x142847a20
namespace ns_lambda_d3d942f2_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_d3d942f2_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_d3d942f2_operator_call

// @f4 0x142847a40
namespace ns_lambda_d3d942f2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_d3d942f2_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_d3d942f2_helper_func_cdecl

// @f4 0x142847b80
namespace ns_lambda_992ea5f0_operator_call {
typedef uint64_t code_t(...);

uint8_t BSStaticTriShapeDB_Builder_AddShape_BSGraphics_TriShape_u_int_u_int_BSStaticTriShapeDB_ShapeID(int64_t a1, int64_t* a2, int a3, int a4, uint64_t a5);

bool lambda_992ea5f0_operator_call(int64_t* a1, uint64_t a2, int64_t a3)
{
    int64_t shapeData;
    uint8_t accepted;
    uint64_t* context;
    uint32_t shapeSum;
    uint64_t extra;

    shapeData = *(int64_t *)(*a1 + 0x78) + (0xffffffff & a3) * 0x28;
    context = (uint64_t *)a1[1];
    shapeSum = *(int *)(shapeData + 0x10) + *(int *)(shapeData + 0xcu) + *(int32_t *)(8 + shapeData);
    extra = *(uint64_t *)(*(uint64_t *)((uint8_t*)context + 0x10) + 0xb0) + (int64_t)*(unsigned int *)context[3u] * 8;
    accepted = BSStaticTriShapeDB_Builder_AddShape_BSGraphics_TriShape_u_int_u_int_BSStaticTriShapeDB_ShapeID(*context, (int64_t *)(a2), *(uint32_t *)(shapeData + 0x20), shapeSum * 3, extra);
    *(uint8_t *)context[1] = accepted;
    *(int *)context[3] = *(int32_t *)context[3] + 1;
    return *(char *)context[1] != '\0';
}
}   // namespace ns_lambda_992ea5f0_operator_call

// @f4 0x142847c40
namespace ns_BSScrapArray_bool_ctor_u_int_u_int_bool {
void BSTArray_bool_BSScrapArrayAllocator_ctor_u_int_u_int_bool(void* apThis);

void* BSScrapArray_bool_ctor_u_int_u_int_bool(void* apThis)
{
	BSTArray_bool_BSScrapArrayAllocator_ctor_u_int_u_int_bool(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_bool_ctor_u_int_u_int_bool

// @f4 0x142847c60
namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_u_int_u_int_bool {
struct Object;
struct Localm18;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(void*, void*, unsigned int, unsigned int);
void BSTArray_bool_BSScrapArrayAllocator_AddN(Object*, void*, unsigned int);

Object* BSTArray_bool_BSScrapArrayAllocator_ctor_u_int_u_int_bool(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	Localm18 kLocalm18;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	BSTArrayBase_ctor(&apThis->k18);
	kLocalm18.p8 = apThis;
	kLocalm18.pVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
	unsigned char r1 = BSTArrayBase_InitialReserve(&apThis->k18, &kLocalm18, (unsigned int)auiArg1, 1);
	if ((unsigned char)r1)
	{
	BSTArray_bool_BSScrapArrayAllocator_AddN(apThis, &auiArg3, (unsigned int)auiArg2);
	}
	return apThis;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_u_int_u_int_bool

// @f4 0x142847cf0
namespace ns_BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int

// @f4 0x142847d10
namespace ns_BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSStaticTriShapeDB_CpuBuffer_BSStaticTriShapeDB_CpuBuffer_u_int_BSIntToType_8

// @f4 0x142847d30
namespace ns_BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int

// @f4 0x142847d50
namespace ns_BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSGraphics_TriShape_BSGraphics_TriShape_u_int_BSIntToType_8

// @f4 0x142847e40
namespace ns_BSTArray_ConstructItems_u_int_u_int_NiBound {
class NiPoint3 {
    float x, y, z;
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& rhs) : m_kCenter(rhs.m_kCenter), m_fRadius(rhs.m_fRadius) {
        m_iRadiusAsInt = rhs.m_iRadiusAsInt;
    }
};

template<unsigned Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    protected:
        void* data;
        unsigned capacity;
    };
};
template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> BoundArray;

template<> template<>
// src: PC_PDB_2019 0x142847e40
void BoundArray::ConstructItems<const NiBound&>(unsigned aiStartIndex, unsigned aiCount, const NiBound& aP0) {
    NiBound* next = static_cast<NiBound*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiBound(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_NiBound

// @f4 0x142847fd0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_113c176a {
struct HashEntry {
    uint64_t key;
    uint32_t value;
    uint32_t pad0C;
    HashEntry* next;
};

struct HashIterator {
    typedef HashEntry Entry;

    HashIterator(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable {
    typedef HashEntry Entry;
    typedef HashIterator Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct RecordOwner {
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
    uint64_t unk70;
    Record* records;
};

struct VisitContext {
    RecordOwner* owner;
    void* target;
};

int lambda_77732676_operator_call(void* target, uint64_t key, Record* record);

// Hands every occupied entry's record to the target until it stops returning 1.
void BSTScatterTableBase_ForEachImpl_lambda_113c176a(HashTable* table, VisitContext* context)
{
    HashTable::Iterator it = table->begin();
    HashEntry* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        uint64_t key = it.current->key;
        Record* records = context->owner->records;
        result = lambda_77732676_operator_call(context->target, key, &records[it.current->value]);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_113c176a

// @f4 0x142848080
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4b97420e {
struct Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40 {
    uint8_t raw[0x28];
};

struct Holder {
    uint8_t pad00[0x78];
    Elem40* arr;
};

struct Visitor {
    Holder* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall lambda_68707ef3_operator_call(void* ctx, uint64_t key, Elem40* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse(Table* table, Visitor* vis) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40* arr = vis->holder->arr;
        uint64_t k = it.cur->key;
        cont = lambda_68707ef3_operator_call(vis->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4b97420e

// @f4 0x142848130
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4 {
struct Visitor;
uint32_t lambda_53e3c4f4_operator_call(Visitor* visitor, void* key, uint32_t value);

// One slot of the map: the key, its value and the chain link, which is null while the slot is free.
struct MapEntry {
    void* key;
    uint32_t value;
    MapEntry* next;
};

// Walks the used slots of a map.
struct MapIterator {
    MapIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    MapIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    MapEntry* entry;
    MapEntry* end;
};

// Scatter table from pointers to numbers.  src: modding community (BSTScatterTable layout)
struct PointerMap {
    void BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4(Visitor* visitor);

    MapIterator begin()
    {
        MapIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    MapEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    MapEntry* sentinel;
    uint64_t unk18;
    MapEntry* entries;
};

// Passes every key and value of the map to the visitor until it answers something other than 1 (go on).
void PointerMap::BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4(Visitor* visitor)
{
    MapIterator it = begin();
    MapEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = lambda_53e3c4f4_operator_call(visitor, it.entry->key, it.entry->value);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_53e3c4f4

// @f4 0x1428481d0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_989cd099 {
// BSTScatterTableBase_ForEachImpl_lambda_989cd099 - name unknown (accepted placeholder, Q9).
// Iterates a sparse table of entries, invoking the callback for each occupied one.

extern "C" int lambda_af23bc16_operator_call(void* a, void* b, uint64_t c);

struct Entry {
    uint64_t object;
    uint32_t index;
    uint32_t unk0c;
    uint64_t handle;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

struct Context {
    void* provider;
    void* sink;
};

void BSTScatterTableBase_ForEachImpl_lambda_989cd099(Table* table, Context* ctx)
{
    Entry* begin = table->entries;
    Entry* it = nullptr;
    Entry* scanEnd = nullptr;
    if (begin)
    {
        it = begin;
        scanEnd = begin + table->count;
        while (it < scanEnd && (it->handle == 0 ? (++it, true) : false))
        {
        }
    }

    Entry* loopEnd = nullptr;
    if (begin)
        loopEnd = begin + table->count;

    int keepGoing = 1;
    if (it == loopEnd)
        goto finished;

process:
    if (keepGoing != 1)
        goto finished;
    {
        uint64_t object = it->object;
        uint64_t base = *(uint64_t*)((char*)ctx->provider + 0x78);
        keepGoing = lambda_af23bc16_operator_call(ctx->sink, (void*)object, base + (uint64_t)it->index * 40);
    }

    do
    {
        ++it;
    } while (it < scanEnd && it->handle == 0);

    if (it != loopEnd)
        goto process;

finished:
    ;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_989cd099

// @f4 0x1428483a0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d13fd16f {
struct Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40 {
    uint8_t raw[0x28];
};

struct Holder {
    uint8_t pad00[0x78];
    Elem40* arr;
};

struct Visitor {
    Holder* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall lambda_5b59a855_operator_call(void* ctx, uint64_t key, Elem40* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse(Table* table, Visitor* vis) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40* arr = vis->holder->arr;
        uint64_t k = it.cur->key;
        cont = lambda_5b59a855_operator_call(vis->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d13fd16f

// @f4 0x142848450
namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_5b59a855 {
struct Pair {
    void* object;
    void* argument;
};
struct Object {
    char pad00[0x20];
    char member[1];  // 20
};
void* BSTScatterTableBase_ForEachImpl_lambda_d13fd16f(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_d13fd16f on the member at +0x20 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachShape_lambda_5b59a855(Object* object, void* argument)
{
    Pair pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_lambda_d13fd16f(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_5b59a855

// @f4 0x142848480
namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_68707ef3 {
struct Pair {
    void* object;
    void* argument;
};
struct Object {
    char pad00[0x20];
    char member[1];  // 20
};
void* BSTScatterTableBase_ForEachImpl_lambda_4b97420e(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_4b97420e on the member at +0x20 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachShape_lambda_68707ef3(Object* object, void* argument)
{
    Pair pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_lambda_4b97420e(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachShape_lambda_68707ef3

// @f4 0x1428484b0
namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_77732676 {
struct Pair {
    void* object;
    void* argument;
};
struct Object {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_lambda_113c176a(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_113c176a on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_77732676(Object* object, void* argument)
{
    Pair pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_lambda_113c176a(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_77732676

// @f4 0x1428484e0
namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_af23bc16 {
struct Pair {
    void* object;
    void* argument;
};
struct Object {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_lambda_989cd099(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_989cd099 on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_af23bc16(Object* object, void* argument)
{
    Pair pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_lambda_989cd099(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_af23bc16

// @f4 0x142848510
namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_ca936b57 {
struct Pair {
    void* object;
    void* argument;
};
struct Object {
    char pad00[0x50];
    char member[1];  // 50
};
void* BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(void* member, Pair* pair);

// Calls BSTScatterTableBase_ForEachImpl_lambda_992ea5f0 on the member at +0x50 with the object and argument as a pair.
void* BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_ca936b57(Object* object, void* argument)
{
    Pair pair;
    pair.object = object;
    pair.argument = argument;
    return BSTScatterTableBase_ForEachImpl_lambda_992ea5f0(object->member, &pair);
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ForEachSrcShape_lambda_ca936b57

// @f4 0x142848540
namespace ns_BSTScatterTableKernel_GetAt_BSPackedCombinedGeomDataExtra {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSPackedCombinedGeomDataExtra(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPackedCombinedGeomDataExtra

// @f4 0x1428485b0
namespace ns_BSTScatterTableBase_KillTable_lambda_39f59bf9_bool {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    uint32_t value;                 // 0x08
    uint32_t unk0c;
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void lambda_39f59bf9_operator_call(EntryOwner* owner, void* key, uint32_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_lambda_39f59bf9_bool(HashMap* map, EntryOwner* owner, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    lambda_39f59bf9_operator_call(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_39f59bf9_bool

// @f4 0x142848670
namespace ns_BSTScatterTableBase_KillTable_lambda_ac2aa2e0_bool {
// src: reasoned name unknown; kept as the placeholder (BSTScatterTableBase<...TriShape*, unsigned int...>::KillTable).
// Empties a TriShape -> id table, releasing each key through the renderer when the owner asks for it, and frees
// the storage when requested.

namespace BSGraphics
{
    class TriShape;
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend struct Table;
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the engine memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state

class Renderer
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void ReleaseTriShape(BSGraphics::TriShape* apShape);
};

extern Renderer* IRendererResourceManager_pInstance;

struct Owner
{
    uint8_t unk00[0xa8];
    bool bReleaseShapes;
};

// The KillTable functor (a lambda capturing its owner).
struct Killer
{
    void operator()(BSGraphics::TriShape* apKey, unsigned int) const
    {
        if (pOwner->bReleaseShapes)
            IRendererResourceManager_pInstance->ReleaseTriShape(apKey);
    }

    Owner* pOwner;
};

struct Entry
{
    BSGraphics::TriShape* key;
    unsigned int value;
    Entry* pNext;
};

struct Table
{
    static void Free(void* apMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
    }

    void BSTScatterTableBase_KillTable_lambda_ac2aa2e0_bool(Killer& aFunctor, bool abFreeMemory);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* unk10;
    Entry* pSentinel;
    Entry* pTable;
};

void Table::BSTScatterTableBase_KillTable_lambda_ac2aa2e0_bool(Killer& aFunctor, bool abFreeMemory)
{
    Entry* entry = pTable;
    if (entry)
    {
        uint32_t remaining = uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Free(pTable);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_ac2aa2e0_bool

// @f4 0x142848740
namespace ns_BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSPackedCombinedGeomDataExtra(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPackedCombinedGeomDataExtra(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra

// @f4 0x1428488b0
namespace ns_BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSPackedCombinedGeomDataExtra_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPackedCombinedGeomDataExtra_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2

// @f4 0x142848a20
namespace ns_BSTScatterTableBase_SetAtImpl_BSPackedCombinedGeomDataExtra {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSPackedCombinedGeomDataExtra(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSPackedCombinedGeomDataExtra

// @f4 0x142848ab0
namespace ns_BSTScatterTableBase_SetAtImpl_BSPackedCombinedGeomDataExtra_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSPackedCombinedGeomDataExtra_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSPackedCombinedGeomDataExtra_2

// @f4 0x142848b50
namespace ns_BSTArray_ctor_u_int_BSPackedCombinedGeomDataExtra {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t count) {
    BSTAlignedHeapArrayAllocatorBase_ctor(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x60);
    return fields;
}
}   // namespace ns_BSTArray_ctor_u_int_BSPackedCombinedGeomDataExtra

// @f4 0x142848bb0
namespace ns_BSTArray_ctor_void_BSPackedCombinedGeomDataExtra {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSPackedCombinedGeomDataExtra(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_void_BSPackedCombinedGeomDataExtra

// @f4 0x142848d40
namespace ns_BSTArray_dtor_BSPackedCombinedGeomDataExtra {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_BSPackedCombinedGeomDataExtra(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_BSPackedCombinedGeomDataExtra

// @f4 0x142848f40
namespace ns_BSTArray_scalar_deleting_dtor_BSPackedCombinedGeomDataExtra {
// The block of a BSTArray whose allocator is not identified yet (its free and destructor are 0x141b11720 / 0x141b11790).
struct PooledArrayAllocator {
    void* data;
    uint32_t capacity;
};

// A heap-allocated BSTArray owned through the global pool (twin of 0x140831990 with another allocator type).
struct PooledArray {
    PooledArrayAllocator allocator;
    BSTArrayBase count;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(PooledArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTAlignedHeapArrayAllocatorBase_dtor(PooledArrayAllocator* allocator);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray* DestroyPooledArray(PooledArray* array, uint32_t flags)
{
    if (array->allocator.data) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&array->allocator);
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTAlignedHeapArrayAllocatorBase_dtor(&array->allocator);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, array, 0);
    }
    return array;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BSPackedCombinedGeomDataExtra

// @f4 0x142848fc0
namespace ns_BSPackedCombinedSharedGeomDataExtra_scalar_deleting_dtor {
extern const unsigned char BSPackedCombinedSharedGeomDataExtra_vftable[];  // BSPackedCombinedSharedGeomDataExtra vftable  // src: RTTI
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;               // MemoryManager initFence

// BSPackedCombinedSharedGeomDataExtra  // src: PDB 1.10.155
struct BSPackedCombinedSharedGeomDataExtra
{
    const unsigned char* vftable;  // +0
    char pad[0xb0 - 8];
    void* pGeomDataIDA;            // +0xb0
};

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void BSPackedCombinedGeomDataExtra_dtor(void* self);                           // ~BSPackedCombinedGeomDataExtra  // src: PDB 1.10.155

// BSPackedCombinedSharedGeomDataExtra::`scalar deleting destructor'  // src: PDB 1.10.155
BSPackedCombinedSharedGeomDataExtra* BSPackedCombinedSharedGeomDataExtra_scalar_deleting_dtor(BSPackedCombinedSharedGeomDataExtra* self, int flags)
{
    void* pGeomDataIDA = self->pGeomDataIDA;
    self->vftable = BSPackedCombinedSharedGeomDataExtra_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pGeomDataIDA, false);
    BSPackedCombinedGeomDataExtra_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPackedCombinedSharedGeomDataExtra_scalar_deleting_dtor

// @f4 0x14284a0b0
namespace ns_BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_u_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_u_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSStaticTriShapeDB_CpuBuffer_u_int

// @f4 0x14284a140
namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_u_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_u_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSPackedCombinedGeomDataExtra_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSPackedCombinedGeomDataExtra_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSGraphics_TriShape_u_int

// @f4 0x14284a1d0
namespace ns_BSFadeNode_SetMergedGeomBoundArrayAllocSize {
// Heap block of a BSTArray with aligned storage.  src: RTTI (class key)
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    // Lets BSTArrayBase grow or free the block.  src: RTTI (vtable)
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;
    uint32_t capacity;  // 0x08
};

// BSTArray of 16-byte aligned elements.
// The element count with the shared resize code.
struct ResizableArrayBase : BSTArrayBase
{
    void BSTArrayBase_SetAllocSize(IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);
};

struct AlignedArray : BSTAlignedHeapArrayAllocator<16>, ResizableArrayBase
{
    void SetSize(uint32_t newSize)
    {
        AllocatorFunctor allocator(this);
        BSTArrayBase_SetAllocSize(allocator, capacity, newSize, 0x10);
    }
};

// Owner of a 16-byte element array at 0x180.
struct AlignedArrayOwner
{
    uint8_t pad000[0x180];
    AlignedArray items;  // 0x180

    void BSFadeNode_SetMergedGeomBoundArrayAllocSize(uint32_t newSize);
};

// Resizes the element array.
void AlignedArrayOwner::BSFadeNode_SetMergedGeomBoundArrayAllocSize(uint32_t newSize)
{
    items.SetSize(newSize);
}
}   // namespace ns_BSFadeNode_SetMergedGeomBoundArrayAllocSize

// @f4 0x14284a2e0
namespace ns_BSTObjectArena_begin_void_BSPackedCombinedGeomDataExtra {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_begin_void_BSPackedCombinedGeomDataExtra(Position* result) const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_begin_void_BSPackedCombinedGeomDataExtra(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_void_BSPackedCombinedGeomDataExtra

// @f4 0x142b4bf50
namespace ns_init_BSPackedCombinedGeomDataExtra_TagS {
class BSFixedString;

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPackedCombinedGeomDataExtra_TagS();

// src: The initializer's string literal supplies the name.
void InitializePCDFixedString()
{
    BSFixedString_ctor_char(&BSPackedCombinedGeomDataExtra_TagS, "PCD");
    atexit_atonexit(atexit_BSPackedCombinedGeomDataExtra_TagS);
}
}   // namespace ns_init_BSPackedCombinedGeomDataExtra_TagS

// @f4 0x142b4bf80
namespace ns_init_BSPackedCombinedGeomDataExtra_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPackedCombinedGeomDataExtra_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedGeomDataExtra type by name.  src: STRING "BSPackedCombinedGeomDataExtra"
void init_BSPackedCombinedGeomDataExtra_ms_RTTI()
{
    NiRTTI_ctor(&BSPackedCombinedGeomDataExtra_ms_RTTI, "BSPackedCombinedGeomDataExtra", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSPackedCombinedGeomDataExtra_ms_RTTI

// @f4 0x142b4bfa0
namespace ns_init_BSPackedCombinedSharedGeomDataExtra_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPackedCombinedSharedGeomDataExtra_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPackedCombinedSharedGeomDataExtra type by name.  src: STRING "BSPackedCombinedSharedGeomDataExtra"
void init_BSPackedCombinedSharedGeomDataExtra_ms_RTTI()
{
    NiRTTI_ctor(&BSPackedCombinedSharedGeomDataExtra_ms_RTTI, "BSPackedCombinedSharedGeomDataExtra", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSPackedCombinedSharedGeomDataExtra_ms_RTTI

// @f4 0x142c09560
namespace ns_atexit_BSPackedCombinedGeomDataExtra_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPackedCombinedGeomDataExtra_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSPackedCombinedGeomDataExtra_TagS() { BSFixedString_dtor(&BSPackedCombinedGeomDataExtra_TagS); }
}   // namespace ns_atexit_BSPackedCombinedGeomDataExtra_TagS
