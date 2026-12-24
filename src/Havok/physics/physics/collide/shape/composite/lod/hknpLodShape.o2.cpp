// Functions of Havok/physics/physics/collide/shape/composite/lod/hknpLodShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f93090
namespace ns_hknpLodShape_castRayImpl {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[256];

struct hknpShapeKeyPath {
    hkUint32 m_key;
    int m_size;

    void appendSubKey(hkUint32 subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    hkUint32 m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpCollisionQueryCollector;

struct hknpCollisionQuery {
    uint8_t pad[0x18];
    hkUint8 m_levelOfDetail;
    uint8_t pad2[0x30];
};

struct hknpRayCastQuery {
    hknpCollisionQuery base;
    uint8_t m_ray[0x30];
    hkUint32 m_flags;
    uint8_t pad[0x0c];
};

struct hknpQueryFilterData;

struct hknpShape {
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
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
};

struct hknpLodShape {
    uint8_t pad[0x12];
    hkUint8 m_numShapeKeyBits;
    uint8_t pad1[0x60 - 0x13];
    int m_numLevelsOfDetail;
    uint8_t pad2[168 - 100];
    const hknpShape* m_shapes[8];

    // src: PC_PDB_2019 0x141f93090
    void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
};

void hknpLodShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.base.m_levelOfDetail < lod)
        lod = query.base.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->castRayImpl(queryContext, query, targetShapeFilterData, targetLodShapeInfo, collector);
}
}   // namespace ns_hknpLodShape_castRayImpl

// @f4 0x141f931d0
namespace ns_hknpLodShape_buildSurfaceGeometry {
struct IndexedObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0(void* arg, void* range, void* extra);
};

struct Container {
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
    uint32_t count;
    uint32_t unk64;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    IndexedObject* items[1];
};

struct Range {
    uint64_t unk00;
    uint64_t unk08;
    int32_t limit;
};

void* hknpLodShape_buildSurfaceGeometry(Container* container, void* result, Range* range, void* extra)
{
    int32_t index = (int32_t)container->count - 1;
    if (range->limit < index)
        index = range->limit;

    IndexedObject* item = container->items[index];
    item->unke0(result, range, extra);
    return result;
}
}   // namespace ns_hknpLodShape_buildSurfaceGeometry

// @f4 0x141f93230
namespace ns_hknpLodShape_operator_delete {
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

void hknpLodShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpLodShape_operator_delete

// @f4 0x141f932a0
namespace ns_hknpLodShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpLodShape_dtor(void* self);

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
    hknpLodShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpLodShape_scalar_deleting_dtor
