// Functions of Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ab77c0
namespace ns_hkIndexedTransformSet_calculateMatrix_int_hkMatrix4f {
// src: PC_PDB_2019 0x141ab77c0
// Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp

struct hkMeshBoneIndexMapping
{
    hkArray<hkInt16> m_mapping;
};

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    void calculateMatrix(int index, hkMatrix4f& matrixOut) const;

    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<hkInt16> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};

void hkIndexedTransformSet::calculateMatrix(int index, hkMatrix4f& matrixOut) const
{
    const hkMatrix4f* matrices = m_matrices.begin();
    if (m_inverseMatrices.getSize() > 0)
    {
        matrixOut.setMul(matrices[index], m_inverseMatrices[index]);
    }
    else
    {
        matrixOut = matrices[index];
    }
}
}   // namespace ns_hkIndexedTransformSet_calculateMatrix_int_hkMatrix4f

// @f4 0x141ab7d10
namespace ns_hkIndexedTransformSet_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkIndexedTransformSet_vftable[];

Object* hkIndexedTransformSet_ctor(Object* apArg1)
{
    apArg1->m0 = hkIndexedTransformSet_vftable;
    return apArg1;
}
}   // namespace ns_hkIndexedTransformSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ab7d20
namespace ns_hkArrayUtil_construct_hkMatrix4f {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_construct_hkMatrix4f() {
}
}   // namespace ns_hkArrayUtil_construct_hkMatrix4f

// @f4 0x141ab7f00
namespace ns_hkIndexedTransformSet_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkIndexedTransformSet_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkIndexedTransformSet_operator_delete

// @f4 0x141ab7f60
namespace ns_hkIndexedTransformSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkIndexedTransformSet_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkIndexedTransformSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkIndexedTransformSet_scalar_deleting_dtor

// @f4 0x141ab7fc0
namespace ns_hkArrayBase_hkMatrix4f_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ab7fc0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkMatrix4f_reserve
