// Functions of Umbra/PortalCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <math.h>
#include <new>

// @f4 0x142915a90
namespace ns_Umbra_PortalCuller_init {
void operator_delete_void_void(void* memory);

namespace Umbra
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

struct AABB
{
    Vec3 min;
    Vec3 max;
};

struct Quad
{
    float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
    Quad() { x0=0; y0=0; z0=0; x1=0; y1=0; z1=0; x2=0; y2=0; z2=0; x3=0; y3=0; z3=0; }
    Quad& operator=(const Quad& r)
    {
        x0=r.x0; y0=r.y0; z0=r.z0;
        x1=r.x1; y1=r.y1; z1=r.z1;
        x2=r.x2; y2=r.y2; z2=r.z2;
        x3=r.x3; y3=r.y3; z3=r.z3;
        return *this;
    }
};

class Transformer
{
public:
    uint8_t unknown000[0x80];
    Vec4 direction;
    uint8_t unknown090[0x410];
    Vec4 plane;
    uint8_t unknown4b0[0x20];
    bool flag4d0;
    uint8_t unknown4d1[0x90];
    bool flag561;

    Quad getNearPlaneQuad() const; // ?getNearPlaneQuad@Transformer@Umbra@@QEBA?AUQuad@2@XZ (src: PDB 1.10.155)
};

class StackAlloc
{
public:
    uint8_t unknown000[0x2c];
    void* allocate(unsigned __int64 size, const char* name);
};

struct BoundsSource
{
    uint8_t unknown000[0x14];
    AABB bounds;
};

struct BoundsHolder
{
    BoundsSource* source;
};

struct CullState
{
    BoundsHolder* holder;
    StackAlloc stackAlloc;
    int error;
};

class _Umbra_BufferAllocator_ctor
{
public:
    uint8_t unknown000[0x8090];
    _Umbra_BufferAllocator_ctor(); // ??0BufferAllocator@Umbra@@QEAA@XZ (src: PDB 1.10.155)
    uint64_t field8090;
};
typedef _Umbra_BufferAllocator_ctor BufferAllocator;

class MemoryGuard
{
public:
    MemoryGuard(void* memory)
        : memory(memory)
    {
    }
    ~MemoryGuard()
    {
        if (memory)
        {
            operator_delete_void_void(memory);
        }
    }

    void* memory;
};

struct FrustumPlane
{
    FrustumPlane() {}
    FrustumPlane(const Vec4& d, int)
    {
        float dx = d.x;
        float dy = d.y;
        float dz = d.z;
        x = 0;
        y = 0;
        z = 0;
        signX = dx >= 0;
        signY = dy >= 0;
        signZ = dz >= 0;
        hasPlane = false;
    }
    FrustumPlane(const Vec4& p)
        : x(p.x), y(p.y), z(p.z), hasPlane(true) {}
    float x;
    float y;
    float z;
    bool signX;
    bool signY;
    bool signZ;
    bool hasPlane;
};

class TileTraverseTree
{
public:
    uint8_t unknown000[8];
    FrustumPlane plane;
};

class PortalCuller;

struct IntersectFilter;

struct StartCellFinder
{
    PortalCuller* culler;
    IntersectFilter* filter;
    int value;
};

struct Cell
{
    union
    {
        uint32_t firstWord;
        struct
        {
            uint16_t nextFree;
            uint16_t unknown002;
        };
    };
    uint8_t unknown004[0x14];
};

class PortalCuller
{
public:
    CullState* pState;
    Transformer* pTransformer;
    uint8_t unknown010[0x130];
    BufferAllocator* pBufferAllocator;
    float field148;
    uint8_t unknown14c[0x3c];
    uint64_t field188;
    uint8_t unknown190[0x90];
    TileTraverseTree tile;
    uint8_t unknown238[0x78];
    int field2b0;
    uint8_t unknown2b4[0x6ec];
    struct CellPool
    {
        uint16_t cellCount;
        uint8_t unknown002[6];
        Cell* pCells;
        uint16_t freeHead;
        uint16_t usedHead;
        void initPool()
        {
            usedHead = 0;
            pCells[0].firstWord = 0;
            Cell* cells = pCells;
            uint16_t count = cellCount;
            freeHead = 1;
            uint16_t index = 1;
            if (index < count)
            {
                Cell* cell = &cells[1];
                do
                {
                    cell->nextFree = ++index;
                    ++cell;
                }
                while (index < count);
            }
            cells[count - 1].nextFree = 0;
        }
    } pool;
    uint8_t unknown9b4[0x2c8];
    uint8_t cellBuffer[0xffe];
    uint16_t freeCell;
    uint8_t unknown1c80[4];
    float distance;
    bool field1c88;
    uint8_t unknown1c89[7];
    bool init(bool useNearPlane, bool secondFlag, const Umbra::AABB& aabb, int param);
};
}

struct UmbraShape
{
    const void* data;
    int type;
};

struct UmbraAABB
{
    Umbra::Vec3 min;
    Umbra::Vec3 max;
};

namespace Umbra
{
struct IntersectFilter
{
    UmbraShape shape;
};
}

unsigned char UmbraShapeInsideAABB(const UmbraShape* shape, const UmbraAABB* aabb); // ?UmbraShapeInsideAABB@@YAEPEBUUmbraShape@@PEBUUmbraAABB@@@Z (src: shared map)

uint16_t Umbra_PortalCuller_getFreeCell(Umbra::PortalCuller* culler, int param); // ?getFreeCell@PortalCuller@Umbra@@AEAAGH@Z (src: PDB 1.10.155)
bool Umbra_TileTraverseTree_init_Umbra_StartCellFinder(Umbra::TileTraverseTree* tile, const Umbra::Transformer& transformer, const Umbra::IntersectFilter& filter, Umbra::StartCellFinder finder, float value); // ??$init@VStartCellFinder@Umbra@@@TileTraverseTree@Umbra@@QEAA_NAEBVTransformer@1@AEBVIntersectFilter@1@VStartCellFinder@1@M@Z (src: PDB 1.10.155)

// src: PDB 1.10.155
bool Umbra::PortalCuller::init(bool useNearPlane, bool secondFlag, const Umbra::AABB& aabb, int param)
{
    this->pool.initPool();
    this->freeCell = Umbra_PortalCuller_getFreeCell(this, 0);
    this->field1c88 = secondFlag && this->pTransformer->flag4d0 == 0;
    if (this->pTransformer->flag561)
        useNearPlane = true;
    if (useNearPlane)
    {
        float dirX = this->pTransformer->direction.x;
        float dirY = this->pTransformer->direction.y;
        float dirZ = this->pTransformer->direction.z;
        float dot = dirY * this->pTransformer->plane.y + dirX * this->pTransformer->plane.x + dirZ * this->pTransformer->plane.z + this->pTransformer->direction.w;
        this->distance = -(dot / sqrtf(dirY * dirY + dirX * dirX + dirZ * dirZ));
    }
    Umbra::IntersectFilter filter;
    Umbra::Quad quad;
    if (aabb.max.x >= aabb.min.x && aabb.max.y >= aabb.min.y && aabb.max.z >= aabb.min.z)
    {
        filter.shape.type = 0;
        filter.shape.data = &aabb;
    }
    else if (useNearPlane)
    {
        quad = this->pTransformer->getNearPlaneQuad();
        filter.shape.type = 1;
        filter.shape.data = &quad;
    }
    else
    {
        filter.shape.data = &this->pTransformer->plane;
        filter.shape.type = 2;
    }
    Umbra::CullState* state = this->pState;
    {
        Umbra::BoundsSource* source = state->holder->source;
        UmbraAABB bounds;
        bounds.min.x = source->bounds.min.x;
        bounds.min.y = source->bounds.min.y;
        bounds.min.z = source->bounds.min.z;
        bounds.max = source->bounds.max;
        if (!UmbraShapeInsideAABB(&filter.shape, &bounds))
        {
            state->error = 5;
            return false;
        }
    }
    this->tile.plane = this->pTransformer->flag561
        ? Umbra::FrustumPlane(this->pTransformer->direction, 0)
        : Umbra::FrustumPlane(this->pTransformer->plane);
    {
        Umbra::StartCellFinder finder;
        finder.culler = this;
        finder.filter = &filter;
        finder.value = param;
        if (!Umbra_TileTraverseTree_init_Umbra_StartCellFinder(&this->tile, *this->pTransformer, filter, finder, this->field148) || this->pool.freeHead == 0)
            this->pState->error = 2;
        else if (this->field2b0 == -1)
            this->pState->error = 5;
    }
    if (this->pState->error != 0)
        return false;
    Umbra::MemoryGuard guard(this->pState->stackAlloc.allocate(0x80a0, 0));
    Umbra::BufferAllocator* allocator = new (guard.memory) Umbra::BufferAllocator();
    guard.memory = 0;
    this->pBufferAllocator = allocator;
    if (!allocator)
    {
        this->pState->error = 2;
        return false;
    }
    allocator->field8090 = this->field188;
    memset(this->cellBuffer, 0, 0xffe);
    return true;
}
}   // namespace ns_Umbra_PortalCuller_init
