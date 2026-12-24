// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <stddef.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x141c590b0
namespace ns_NiPSysMeshEmitter_AddGeometryEmitter {
// src: PC_PDB_2019 0x141c590b0

class BSTriShape {
public:
    virtual ~BSTriShape();
    virtual void Delete();

    void IncRefCount() {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            Delete();
    }

private:
    long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object) : m_object(object) {}

    T* m_object;
};

template <class T>
class NiTNewInterface {};

template <class T, class Alloc>
class NiTArray {
public:
    unsigned int AddFirstEmpty(const T& element);
};

class NiPSysMeshEmitter {
public:
    void AddGeometryEmitter(BSTriShape* pkGeomEmitter);

private:
    char reservedBeforeChanged[0xa0];
    bool bGeomListChanged;
    char reservedBeforeEmitters[0xf];
    NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > m_kGeomEmitterArray;
};

void NiPSysMeshEmitter::AddGeometryEmitter(BSTriShape* pkGeomEmitter) {
    if (!pkGeomEmitter)
        return;

    NiPointer<BSTriShape> emitter(pkGeomEmitter);
    pkGeomEmitter->IncRefCount();
    m_kGeomEmitterArray.AddFirstEmpty(emitter);
    pkGeomEmitter->DecRefCount();
    bGeomListChanged = true;
}
}   // namespace ns_NiPSysMeshEmitter_AddGeometryEmitter

// @f4 0x141c59110
namespace ns_NiPSysMeshEmitter_AddNiGeometryEmitter {
struct RefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;

    long refCount;
};

struct OwnerObject
{
    uint8_t unk00[0xc8];
    void* listener;
};

void NiTArray_AddFirstEmpty_NiPointer_NiGeometry(void* self, RefObject** object);

void NiPSysMeshEmitter_AddNiGeometryEmitter(OwnerObject* owner, RefObject* object)
{
    if (object != 0)
    {
        RefObject* current = object;
        _InterlockedIncrement(&object->refCount);
        NiTArray_AddFirstEmpty_NiPointer_NiGeometry((uint8_t*)owner + 0xc8, &current);
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk08();
    }
}
}   // namespace ns_NiPSysMeshEmitter_AddNiGeometryEmitter

// @f4 0x141c593e0
namespace ns_NiPSysMeshEmitter_QEmitRateMultiplier {
struct Emitter {
    char pad[0xa0];
    bool dirty;
    float value;
    bool enabled;
};

void NiPSysMeshEmitter_RecomputeCDFs(Emitter* self);

float NiPSysMeshEmitter_QEmitRateMultiplier(Emitter* self)
{
    if (self->enabled) {
        if (self->dirty) {
            NiPSysMeshEmitter_RecomputeCDFs(self);
            self->dirty = false;
        }
        return powf(self->value * 0.00004f, 0.33333f);
    }
    return 1.0f;
}
}   // namespace ns_NiPSysMeshEmitter_QEmitRateMultiplier

// @f4 0x141c59440
namespace ns_NiPSysMeshEmitter_QRadiusMultiplier {
extern "C" float powf(float, float);

class NiPSysMeshEmitter
{
    char pad0[0x98];
protected:
    bool bGeomListChanged;            // 0xA0
    float fSurfaceArea;               // 0xA4
    bool bUseEmitterSizeAdjustments;  // 0xA8
    void RecomputeCDFs();
    virtual float QRadiusMultiplier();
};

// src: PC_PDB_2019 0x141c59440
float NiPSysMeshEmitter::QRadiusMultiplier()
{
    if (bUseEmitterSizeAdjustments)
    {
        if (bGeomListChanged)
        {
            RecomputeCDFs();
            bGeomListChanged = false;
        }

        return powf(fSurfaceArea * 4e-5f, 0.33333f);
    }

    return 1.0f;
}
}   // namespace ns_NiPSysMeshEmitter_QRadiusMultiplier

// @f4 0x141c594a0
namespace ns_NiPSysMeshEmitter_ComputeInitialPositionAndVelocity {
struct Mesh
{
    char pad000[0x140];
    void* data;                 // 0x140
};

struct Slot
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class NiPSysMeshEmitter
{
public:
    void NiPSysMeshEmitter_ComputeInitialPositionAndVelocity(void* a, void* b);

    void NiPSysMeshEmitter_EmitFromFace(Mesh* mesh, Slot* slot, void* a, void* b);
    void NiPSysMeshEmitter_EmitFromSkinnedVertex(Mesh* mesh, void* a, void* b);
    void NiPSysMeshEmitter_EmitFromSkinnedFace(Mesh* mesh, Slot* slot, void* a, void* b);
    void NiPSysMeshEmitter_RecomputeCDFs();

    char pad000[0x70];
    void* source;               // 0x70
    char pad078[0x10];
    Slot* slots;      // 0x88
    char pad090[0x10];
    uint8_t dirty;              // 0xa0
    char pad0a1[0x17];
    Mesh** meshes;    // 0xb8
    char pad0c0[4];
    uint16_t meshCount;         // 0xc4
    char pad0c6[0x1e];
    uint32_t mode;              // 0xe4
};

uint32_t WeightedRandom_BinarySearch_float_u_int(void* source, uint32_t count);

void NiPSysMeshEmitter::NiPSysMeshEmitter_ComputeInitialPositionAndVelocity(void* a, void* b)
{
    uint32_t count = meshCount;
    if (count)
    {
        if (dirty)
        {
            NiPSysMeshEmitter_RecomputeCDFs();
            dirty = 0;
        }
        uint32_t index = WeightedRandom_BinarySearch_float_u_int(source, count);
        if (index < meshCount)
        {
            Mesh* mesh = meshes[index];
            if (mesh)
            {
                void* data = mesh->data;
                switch (mode)
                {
                case 1:
                case 3:
                    if (data)
                        NiPSysMeshEmitter_EmitFromSkinnedFace(mesh, &slots[index], a, b);
                    else
                        NiPSysMeshEmitter_EmitFromFace(mesh, &slots[index], a, b);
                    break;
                case 2:
                case 4:
                    break;
                default:
                    if (data)
                        NiPSysMeshEmitter_EmitFromSkinnedVertex(mesh, a, b);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_NiPSysMeshEmitter_ComputeInitialPositionAndVelocity

// @f4 0x141c5ab70
namespace ns_WeightedRandom_BinarySearch {
extern "C" float BSRandom_Float0To1();

// Locates a generated value within a sorted array of floats, returning the
// index of a match or the position at which the value belongs.
int WeightedRandom_BinarySearch_float_u_int(float* values, int count)
{
    if (count == 1)
        return 0;

    float value = BSRandom_Float0To1();
    int low = 0;
    int high = count - 1;
    if (high < 0)
        return 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        float x = values[mid];

        // A gap immediately before this element fixes the insertion point.
        if (x > value && (mid == 0 || value > values[mid - 1]))
            return mid;

        if (!(x >= value))
            low = mid + 1;
        else if (x > value)
            high = mid - 1;
        else
            return mid;
    }
    return 0;
}
}   // namespace ns_WeightedRandom_BinarySearch

// @f4 0x141c5aeb0
namespace ns_CreateNS_NiPSysMeshEmitter_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysMeshEmitter_CreateObject();

void CreateNS_NiPSysMeshEmitter_Create(void)
{
    NiPSysMeshEmitter_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysMeshEmitter_Create

// @f4 0x141c5aec0
namespace ns_NiBinaryStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiBinaryStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5aee0
namespace ns_NiBinaryStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType {
// Data stream with a running position; reads go through its sixth virtual function.
class DataStream
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual uint64_t ReadBytes(void* buffer, uint32_t size);

    uint64_t position;  // 0x08

    void NiBinaryStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType(uint32_t* value);
};

// Reads a 32-bit value and advances the position by the bytes read.
void DataStream::NiBinaryStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType(uint32_t* value)
{
    position += ReadBytes(value, sizeof(*value));
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5af00
namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5af20
namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType {
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace ns_NiBinaryStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5af40
namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5af70
namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace ns_NiStreamLoadEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5afa0
namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_InitialVelocityType

// @f4 0x141c5afd0
namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveEnum_NiPSysMeshEmitter_MeshEmissionType

// @f4 0x141c5b000
namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_ctor {
// Constructor helper calls.  src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
// constructor: initializes the allocator base and the element-count base.  src: PDB 1.10.155
struct FloatArrayArray {
    BSTArrayHeapAllocator allocator; // offset 0
    BSTArrayBase base;               // offset 0x10
};

FloatArrayArray* BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_ctor(FloatArrayArray* self) {
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_ctor

// @f4 0x141c5b050
namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_ctor {
// NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_BSTriShape {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>> (src: RTTI)
extern const void* const NiTArray_vftable_6[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_NiPointer_BSTriShape_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>(maxSize, growBy)
NiTArray_NiPointer_BSTriShape* ConstructNiTArray_NiPointer_BSTriShape(NiTArray_NiPointer_BSTriShape* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_vftable_6;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiTNewInterface_NiPointer_BSTriShape_Allocate(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_ctor

// @f4 0x141c5b0a0
namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_ctor {
// NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiGeometry {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>> (src: RTTI)
extern const void* const NiTArray_vftable_7[];
// NiTNewInterface allocation (count elements)
void* NiTNewInterface_NiPointer_NiGeometry_Allocate(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>(maxSize, growBy)
NiTArray_NiPointer_NiGeometry* ConstructNiTArray_NiPointer_NiGeometry(NiTArray_NiPointer_NiGeometry* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = NiTArray_vftable_7;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiTNewInterface_NiPointer_NiGeometry_Allocate(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_ctor

// @f4 0x141c5b0f0
namespace ns_NiTObjectArray_NiPointer_BSTriShape_ctor {
// src: RTTI (the vftable names the element type as NiPointer<BSTriShape>)
class BSTriShape {};
template <class T> class NiPointer {};
template <class T> class NiTNewInterface {};

// Allocates and zero-fills the element block for the requested capacity.
void* NiTNewInterface_NiPointer_BSTriShape_Allocate(uint32_t count);

#pragma pack(push, 2)
// src: RTTI (vftable of NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape>>>)
template <class T, class Alloc>
class NiTArray {
public:
    NiTArray(uint16_t count, uint16_t growBy);
    virtual void Unk00() {}
    T* m_pBase;
    uint16_t m_uiSize;
    uint32_t m_uiAllocated;
    uint16_t m_uiGrowBy;
};

// src: RTTI (vftable of NiTObjectArray<NiPointer<BSTriShape>>)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray(uint16_t count, uint16_t growBy)
        : NiTArray<T, NiTNewInterface<T> >(count, growBy) {}
};
#pragma pack(pop)

template <class T, class Alloc>
NiTArray<T, Alloc>::NiTArray(uint16_t count, uint16_t growBy)
{
    m_uiSize = count;
    m_uiGrowBy = growBy;
    m_uiAllocated = 0;
    if (count)
        m_pBase = static_cast<T*>(NiTNewInterface_NiPointer_BSTriShape_Allocate(count));
    else
        m_pBase = nullptr;
}

template class NiTObjectArray<NiPointer<BSTriShape> >;
}   // namespace ns_NiTObjectArray_NiPointer_BSTriShape_ctor

// @f4 0x141c5b150
namespace ns_NiTObjectArray_NiPointer_NiGeometry_ctor {
struct NiTArray_NiGeometry { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const NiTArray_vftable_7[]; extern const void* const NiTObjectArray_NiPointer_NiGeometry_vftable[];
void* NiTNewInterface_NiPointer_NiGeometry_Allocate(size_t count);
NiTArray_NiGeometry* ConstructNiTObjectArray_NiPointer_NiGeometry(NiTArray_NiGeometry* a, uint16_t maxSize, uint16_t growBy) { a->vtable = NiTArray_vftable_7; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)NiTNewInterface_NiPointer_NiGeometry_Allocate(maxSize); else a->m_pBase = nullptr; a->vtable = NiTObjectArray_NiPointer_NiGeometry_vftable; return a; }
}   // namespace ns_NiTObjectArray_NiPointer_NiGeometry_ctor

// @f4 0x141c5b1b0
namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            BSTArrayBase_dtor(&item->base);
            BSTArrayHeapAllocator_dtor(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor

// @f4 0x141c5b2f0
namespace ns_NiPSysMeshEmitter_dtor {
class NiGeometry;
class BSTriShape;

template<class T> class NiPointer {
public:
    T* object;
};

void NiTNewInterface_NiPointer_NiGeometry_Deallocate(NiPointer<NiGeometry>* items);
void NiTNewInterface_NiPointer_BSTriShape_Deallocate(NiPointer<BSTriShape>* items);

template<class T> class NiTNewInterface {
public:
    static void Deallocate(T* items);
};

template<> inline void NiTNewInterface<NiPointer<NiGeometry> >::Deallocate(NiPointer<NiGeometry>* items) {
    NiTNewInterface_NiPointer_NiGeometry_Deallocate(items);
}

template<> inline void NiTNewInterface<NiPointer<BSTriShape> >::Deallocate(NiPointer<BSTriShape>* items) {
    NiTNewInterface_NiPointer_BSTriShape_Deallocate(items);
}

template<class T, class Alloc> class NiTArray {
public:
    __forceinline virtual ~NiTArray() {
        Alloc::Deallocate(base);
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t escapeSize;
    uint16_t growBy;
};

typedef NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > > GeometryArray;
typedef NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > > TriShapeArray;

struct ShapeGroup;
void BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor(ShapeGroup* group);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ShapeGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct GeometryCollector;
void NiPSysModifier_dtor(GeometryCollector* collector);

struct ShapeArray {
    __forceinline void Destroy() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct GeometryCollector {
    void NiPSysMeshEmitter_dtor();

    uint8_t unk00[0x70];
    ShapeArray array;
    ShapeGroup group;
    TriShapeArray shapes;
    GeometryArray geometries;
};

// Destroys the members, then the base.
void GeometryCollector::NiPSysMeshEmitter_dtor() {
    geometries.GeometryArray::~GeometryArray();
    shapes.TriShapeArray::~TriShapeArray();
    BSTArray_BSTArray_float_BSTArrayHeapAllocator_BSTArrayHeapAllocator_dtor(&group);
    array.Destroy();
    NiPSysModifier_dtor(this);
}
}   // namespace ns_NiPSysMeshEmitter_dtor

// @f4 0x141c5b380
namespace ns_NiPSysMeshEmitter_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiPSysMeshEmitter_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_NiPSysMeshEmitter_operator_new

// @f4 0x141c5b3d0
namespace ns_NiPSysMeshEmitter_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiPSysMeshEmitter_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_NiPSysMeshEmitter_operator_delete

// @f4 0x141c5b410
namespace ns_NiPointer_NiGeometry_operator_assign {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiGeometry_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiGeometry_operator_assign

// @f4 0x141c5b4a0
namespace ns_NiPointer_BSTriShape_vector_deleting_dtor {
// src: PC_PDB_2019 0x141c5b4a0

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct BSTriShape
{
    void** vtbl;
    volatile long m_uiRefCount;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct NiPointerArrayCookie
{
    int count;
    uint32_t alignment;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(BSTriShape* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(BSTriShape*))vt[1])(o);
        }
    }
}

void* DestroyBSTriShapePointers(NiPointer<BSTriShape>* self, unsigned int flags)
{
    if (flags & 2)
    {
        NiPointerArrayCookie* header = reinterpret_cast<NiPointerArrayCookie*>(self) - 1;
        int count = header->count;
        NiPointer<BSTriShape>* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_BSTriShape_vector_deleting_dtor

// @f4 0x141c5b590
namespace ns_NiPointer_NiGeometry_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_NiGeometry_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_NiGeometry_vector_deleting_dtor

// @f4 0x141c5b680
namespace ns_NiTArray_scalar_deleting_dtor_NiPSysMeshEmitter {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_6;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_BSTriShape_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_dtor_NiPSysMeshEmitter(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_6;
    NiTNewInterface_NiPointer_BSTriShape_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiPSysMeshEmitter

// @f4 0x141c5b6f0
namespace ns_NiTArray_scalar_deleting_dtor_NiPSysMeshEmitter_2 {
// The NiTArray vtable address installed by the deleting destructor.  src: RTTI (class key) via the shared symbol map
extern "C" uint8_t NiTArray_vftable_7[];

// Releases the array's elements and its backing block.  src: reasoned name
extern "C" void NiTNewInterface_NiPointer_NiGeometry_Deallocate(void* elements);

extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// The array object being destroyed: the vtable and the element block pointer.  src: reasoned name
struct NiGeometryArray {
    void* vtable;       // 0x00
    void* elements;     // 0x08
};

// Tears down the array, releases its elements and returns the block to the engine heap when the low flag bit is
// set.  src: reasoned name
void* NiGeometryArray_Delete(NiGeometryArray* self, uint32_t flags)
{
    *(void**)self = NiTArray_vftable_7;
    NiTNewInterface_NiPointer_NiGeometry_Deallocate(self->elements);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_NiPSysMeshEmitter_2

// @f4 0x141c5b760
namespace ns_NiTObjectArray_NiPointer_BSTriShape_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_6;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_BSTriShape_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_BSTriShape_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_6;
    NiTNewInterface_NiPointer_BSTriShape_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_BSTriShape_scalar_deleting_dtor

// @f4 0x141c5b7d0
namespace ns_NiTObjectArray_NiPointer_NiGeometry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char NiTArray_vftable_7;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiTNewInterface_NiPointer_NiGeometry_Deallocate(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTObjectArray_NiPointer_NiGeometry_scalar_deleting_dtor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &NiTArray_vftable_7;
    NiTNewInterface_NiPointer_NiGeometry_Deallocate(self->items);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_NiTObjectArray_NiPointer_NiGeometry_scalar_deleting_dtor

// @f4 0x141c5b840
namespace ns_NiPSysMeshEmitter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;      // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void NiPSysMeshEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* NiPSysMeshEmitter_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiPSysMeshEmitter_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_NiPSysMeshEmitter_scalar_deleting_dtor

// @f4 0x141c5b8b0
namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_Add {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize_NiPSysMeshEmitter(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_Add(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize_NiPSysMeshEmitter(object, count + object->unknown016, capacity);
    NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(object, count, source);
    return count;
}
}   // namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_Add

// @f4 0x141c5b900
namespace ns_NiTArray_AddFirstEmpty_NiPointer_BSTriShape {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTriShape : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141c5b900
template <>
unsigned int NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::AddFirstEmpty(const NiPointer<BSTriShape>& element)
{
    if (element == NiPointer<BSTriShape>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<BSTriShape>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_AddFirstEmpty_NiPointer_BSTriShape

// @f4 0x141c5b9e0
namespace ns_NiTArray_AddFirstEmpty_NiPointer_NiGeometry {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141c5b9e0
template <>
unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::AddFirstEmpty(const NiPointer<NiGeometry>& element)
{
    if (element == NiPointer<NiGeometry>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiGeometry>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_AddFirstEmpty_NiPointer_NiGeometry

// @f4 0x141c5bca0
namespace ns_BSTArray_Clear_NiPSysMeshEmitter {
// A BSTArray laid out as its heap block followed by the array base.
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys every inner array, frees the outer storage when asked to and empties it.
void BSTArray_Clear_NiPSysMeshEmitter(Array* array, bool freeMemory)
{
    Array* inner = static_cast<Array*>(array->allocator.data);
    if (inner) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            if (inner->allocator.data) {
                inner->allocator.Deallocate();
                inner->base.size = 0;
            }
            BSTArrayBase_dtor(&inner->base);
            BSTArrayHeapAllocator_dtor(&inner->allocator);
            ++inner;
        }
        if (freeMemory)
            array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NiPSysMeshEmitter

// @f4 0x141c5bd30
namespace ns_BSTArray_ConstructDefaultItems_NiPSysMeshEmitter {
struct ArraySlot24 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray { ArraySlot24* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray::ConstructRange(uint32_t index, uint32_t count) { ArraySlot24* p = data + index; for (uint32_t i = 0; i < count; i++) { ArraySlot24* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace ns_BSTArray_ConstructDefaultItems_NiPSysMeshEmitter

// @f4 0x141c5bd80
namespace ns_ConvertHALFToNiPoint3 {
float DirectX_PackedVector_XMConvertHalfToFloat(uint32_t);

float ConvertHALFToNiPoint3(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg2);
    const float callResult1 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value1));
    *reinterpret_cast<float*>(arg1) = callResult1;
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg2 + 0x2);
    const float callResult2 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value4));
    *reinterpret_cast<float*>(arg1 + 0x4) = callResult2;
    const uint16_t value7 = *reinterpret_cast<const uint16_t*>(arg2 + 0x4);
    const float callResult3 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value7));
    *reinterpret_cast<float*>(arg1 + 0x8) = callResult3;
    return callResult3;
}
}   // namespace ns_ConvertHALFToNiPoint3

// @f4 0x141c5bdd0
namespace ns_NiTNewInterface_NiPointer_BSTriShape_Deallocate {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_BSTriShape_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_BSTriShape_Deallocate

// @f4 0x141c5be70
namespace ns_NiTNewInterface_NiPointer_NiGeometry_Deallocate {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiGeometry_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiGeometry_Deallocate

// @f4 0x141c5bf10
namespace ns_BSTArray_DestructItems_NiPSysMeshEmitter {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems_NiPSysMeshEmitter(uint32_t index, uint32_t count);
};

// Destroys count inner arrays starting at index.
void InnerArrayArray::BSTArray_DestructItems_NiPSysMeshEmitter(uint32_t index, uint32_t count)
{
    InnerArray* item = static_cast<InnerArray*>(data) + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        item->Destroy();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_NiPSysMeshEmitter

// @f4 0x141c5bfb0
namespace ns_NiPSysMeshEmitter_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;

class NiPSysMeshEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysMeshEmitter::GetRTTI() const
{
    return &NiPSysMeshEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysMeshEmitter_GetRTTI

// @f4 0x141c5bfc0
namespace ns_NiTArray_GetSize_NiPSysMeshEmitter {
// The owner class of this getter is not in the shared headers yet; declare the
// fields the function touches, by name, at their offsets.
class Struct
{
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t NiTArray_GetSize_NiPSysMeshEmitter();
};

// src: unknown (no class binding in the pack); placeholder name
uint16_t Struct::NiTArray_GetSize_NiPSysMeshEmitter()
{
    return unk12;
}
}   // namespace ns_NiTArray_GetSize_NiPSysMeshEmitter

// @f4 0x141c5bfd0
namespace ns_NiSymmetricRandom {
void BSRandom_Float(float, float);

void NiSymmetricRandom()
{
    BSRandom_Float(-1.0f, 1.0f);
}
}   // namespace ns_NiSymmetricRandom

// @f4 0x141c5bff0
namespace ns_NiUnitRandom {
void BSRandom_Float0To1();

void NiUnitRandom(void)
{
    BSRandom_Float0To1();
    return;
}
}   // namespace ns_NiUnitRandom

// @f4 0x141c5c000
namespace ns_BSPositionData_QData {
struct Self {
    long long unk00, unk08, unk10;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x18
long long BSPositionData_QData(Self* self)
{
    return self->value;
}
}   // namespace ns_BSPositionData_QData

// @f4 0x141c5c010
namespace ns_BSPositionData_QSkinningData {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * BSPositionData_QSkinningData();
};

// BSPositionData_QSkinningData: returns the pointer stored at offset 0x20 of the object.
void * Object20::BSPositionData_QSkinningData()
{
    return this->unk20;
}
}   // namespace ns_BSPositionData_QSkinningData

// @f4 0x141c5c020
namespace ns_NiPointer_NiGeometry_Release {
// NiPointer_NiGeometry_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiGeometry_Release(Inner* a_object);
};

void Object::NiPointer_NiGeometry_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiGeometry_Release

// @f4 0x141c5c040
namespace ns_NiPSysModifier_SetActive {
struct Object
{
    uint8_t unk00[0x28];
    uint8_t value; // 0x28
};

// Sets the 8-bit field at offset 0x28.
void NiPSysModifier_SetActive(Object* object, uint8_t value)
{
    object->value = value;
}
}   // namespace ns_NiPSysModifier_SetActive

// @f4 0x141c5c050
namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class BSTriShape : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_4;
    extern NiPointer<BSTriShape> NiTArray_tcmp_4;
    void atexit_NiTArray_tcmp_NiPSysMeshEmitter();
    int atexit_atonexit(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >
{
public:
    virtual ~NiTArray();
    NiPointer<BSTriShape>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element);
};

// src: PC_PDB_2019 0x141c5c050
void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::SetAt(unsigned int uiIndex, const NiPointer<BSTriShape>& element)
{
    if (!(NiTArray_local_static_guard_4 & 1)) {
        NiTArray_local_static_guard_4 |= 1;
        NiTArray_tcmp_4.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiPSysMeshEmitter);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_4)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_4) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_4)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_4) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt

// @f4 0x141c5c120
namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiGeometry : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int NiTArray_local_static_guard_5;
    extern NiPointer<NiGeometry> NiTArray_tcmp_5;
    void atexit_NiTArray_tcmp_NiPSysMeshEmitter_2();
    int atexit_atonexit(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiGeometry>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element);
};

// src: PC_PDB_2019 0x141c5c120
void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::SetAt(unsigned int uiIndex, const NiPointer<NiGeometry>& element)
{
    if (!(NiTArray_local_static_guard_5 & 1)) {
        NiTArray_local_static_guard_5 |= 1;
        NiTArray_tcmp_5.m_pObject = 0;
        atexit_atonexit(atexit_NiTArray_tcmp_NiPSysMeshEmitter_2);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != NiTArray_tcmp_5)
            ++m_usESize;
    } else if (element != NiTArray_tcmp_5) {
        if (m_pBase[uiIndex] == NiTArray_tcmp_5)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != NiTArray_tcmp_5) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt

// @f4 0x141c5c1f0
namespace ns_NiTArray_SetAtGrow_u_int_NiPointer_BSTriShape {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_NiPSysMeshEmitter(Object* object, uint32_t index);
void NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_u_int_NiPointer_BSTriShape(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize_NiPSysMeshEmitter(object, object->offset + index);
    }
    NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(object, index, context);
    return index;
}
}   // namespace ns_NiTArray_SetAtGrow_u_int_NiPointer_BSTriShape

// @f4 0x141c5c240
namespace ns_NiTArray_SetAtGrow_u_int_NiPointer_NiGeometry {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize_NiPSysMeshEmitter_2(Object* object, uint32_t index);
void NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow_u_int_NiPointer_NiGeometry(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize_NiPSysMeshEmitter_2(object, object->offset + index);
    }
    NiTArray_NiPointer_NiGeometry_NiTNewInterface_NiPointer_NiGeometry_SetAt(object, index, context);
    return index;
}
}   // namespace ns_NiTArray_SetAtGrow_u_int_NiPointer_NiGeometry

// @f4 0x141c5c290
namespace ns_BSTArray_SetSize_NiPSysMeshEmitter {
// src: PC_PDB_2019 0x141c5c290 (Gamebryo/CoreLibs/NiParticle/NiPSysMeshEmitter.cpp)
// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element;
// growing past the capacity allocates or reallocates (returning false when that fails), then constructs the new
// elements; shrinking destroys the extra ones.

// BSTArrayBase::~BSTArrayBase / BSTArrayHeapAllocator::~BSTArrayHeapAllocator (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// BSTArray<float, BSTArrayHeapAllocator> (the element; only its destructor is used here)
class NiPSysFloatArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~NiPSysFloatArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// BSTArray<BSTArray<float, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
class NiPSysFloatArrayArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize_NiPSysMeshEmitter(uint32_t aiNewSize);

    // ConstructDefaultItems / DestructItems
    void BSTArray_ConstructDefaultItems_NiPSysMeshEmitter(uint32_t auiStart, uint32_t auiCount);
    void BSTArray_DestructItems_NiPSysMeshEmitter(uint32_t auiStart, uint32_t auiCount);
};

bool NiPSysFloatArrayArray::BSTArray_SetSize_NiPSysMeshEmitter(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        NiPSysFloatArray* pData = (NiPSysFloatArray*)data;
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~NiPSysFloatArray();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = capacity;
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(NiPSysFloatArray));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(NiPSysFloatArray));
            if (bResult)
                BSTArray_ConstructDefaultItems_NiPSysMeshEmitter(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_DestructItems_NiPSysMeshEmitter(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_NiPSysMeshEmitter(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_SetSize_NiPSysMeshEmitter

// @f4 0x142af2400
namespace ns_init_NiPSysMeshEmitter_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysMeshEmitter_ms_RTTI;
extern TypeInfo NiPSysEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysMeshEmitter type by name.  src: STRING "NiPSysMeshEmitter"
void init_NiPSysMeshEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysMeshEmitter_ms_RTTI, "NiPSysMeshEmitter", &NiPSysEmitter_ms_RTTI);
}
}   // namespace ns_init_NiPSysMeshEmitter_ms_RTTI

// @f4 0x142bfe240
namespace ns_atexit_NiTArray_tcmp_NiPSysMeshEmitter {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NiTArray_tcmp_4;

void atexit_NiTArray_tcmp_NiPSysMeshEmitter()
{
    RefObject* object = NiTArray_tcmp_4;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiPSysMeshEmitter

// @f4 0x142bfe260
namespace ns_atexit_NiTArray_tcmp_NiPSysMeshEmitter_2 {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NiTArray_tcmp_5;

void atexit_NiTArray_tcmp_NiPSysMeshEmitter_2()
{
    RefObject* object = NiTArray_tcmp_5;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiPSysMeshEmitter_2
