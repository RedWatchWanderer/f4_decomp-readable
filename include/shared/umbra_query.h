#pragma once
// What a query of the Umbra library works with (src: PC_PDB_2019: names and methods; the names of the members are guessed).
#include "shared/umbra_types.h"
#include <new>
#include <stdint.h>

namespace Umbra {
class Visibility;
class CameraTransform;
class ObjectDistanceParams;
class OcclusionBuffer;
class ImpTome;
class DebugRenderer;

// The public classes are only memory; the real object begins at the first address in it that fits.
template <class Implementation, class Public> Implementation* getImplementation(Public* object)    // name guessed
{
    if (!object)
        return NULL;
    const uintptr_t mask = __alignof(Implementation) - 1;
    return reinterpret_cast<Implementation*>((reinterpret_cast<uintptr_t>(object) + mask) & ~mask);
}

class Vector4
{
public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    Vector4(const Vector4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    float x;
    float y;
    float z;
    float w;
};

class Query
{
public:
    enum ErrorCode
    {
        ERROR_OK = 0,
        ERROR_GENERIC_ERROR = 1,
        ERROR_OUT_OF_MEMORY = 2,
        ERROR_INVALID_ARGUMENT = 3,
        ERROR_SLOTDATA_UNAVAILABLE = 4,
        ERROR_OUTSIDE_SCENE = 5,
        ERROR_NO_TOME = 6,
        ERROR_UNSUPPORTED_OPERATION = 7,
        ERROR_NO_PATH = 8
    };
    enum VisibilityQueryFlags
    {
        QUERYFLAG_IGNORE_CAMERA_POSITION = 2,
        QUERYFLAG_REFERENCE = 4,
        QUERYFLAG_IGNORE_OBJECT_OPTIMIZATIONS = 8,
        DEBUGFLAG_VIEWCELL = 0x10,
        DEBUGFLAG_PORTALS = 0x20,
        DEBUGFLAG_VISIBILITY_LINES = 0x40,
        DEBUGFLAG_OBJECT_BOUNDS = 0x80,
        DEBUGFLAG_VISIBLE_VOLUME = 0x100,
        DEBUGFLAG_VIEW_FRUSTUM = 0x200,
        DEBUGFLAG_STATISTICS = 0x400
    };

    ErrorCode queryPortalVisibility(unsigned int flags, const Visibility& visibility, const CameraTransform& camera, float distance,
        float accurateOcclusionThreshold, const ObjectDistanceParams* distanceParams, int jobIndex, int numTotalJobs, int gridWidth);

private:
    unsigned char m_mem[102400];
};

// What the public Query holds.
struct QueryState
{
    const ImpTome* m_tome;           // 0x00
    void* unk08[7];
    DebugRenderer* m_debugRenderer;  // 0x40
};

// Memory that is given out and taken back in the order of a stack.
class StackAlloc
{
public:
    void* allocate(size_t size, const char* info);
    void deallocate(void* ptr);

private:
    void* unk00[5];
};

class Transformer;

class QueryContext
{
public:
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();

    QueryState* getState() { return m_state; }
    StackAlloc* getAllocator() { return &m_allocator; }
    // Name guessed: whether the query is to run on an SPU, a helper processor of the PlayStation 3 (see Query::setSpuUsage).
    bool usesSpu() const { return false; }
    void visualizeFrustum(const Transformer& transformer, Vector4 color);

private:
    QueryState* m_state;       // 0x00
    StackAlloc m_allocator;    // 0x08
    int unk30;

public:
    Query::ErrorCode m_error;    // 0x34
    unsigned int m_flags;        // 0x38

private:
    void* unk40[6];
};

// Packs the parameters of a query for an SPU.
class QueryWrapper
{
public:
    enum QueryId
    {
        PORTAL_VISIBILITY    // name and value not known
    };

    QueryWrapper(QueryContext& context);
    ~QueryWrapper();

    void put(const Visibility* visibility);
    void put(const CameraTransform* camera, unsigned int unk2);
    template <class T> void put(T* value, unsigned int unk2);
    void dispatch(QueryId query);

private:
    void* unk00[7];
};

class ImpCameraTransform
{
public:
    float m_cameraToWorld[4][4];    // 0x000, meaning not certain
    unsigned char unk040[0x174];
    bool m_isSeparate;              // 0x1b4
};

class Transformer
{
public:
    Transformer(const ImpCameraTransform& camera, float distance, int jobIndex, int numTotalJobs, int gridWidth);

    const Vector3& getCameraPos() const { return m_cameraPos; }

private:
    unsigned char unk000[0x4a0];
    Vector3 m_cameraPos;    // 0x4a0
    unsigned char unk4ac[0xe4];
};

class ImpVisibility
{
public:
    void* m_outputObjects;             // 0x00
    void* m_outputClusters;            // 0x08
    OcclusionBuffer* m_outputBuffer;    // 0x10
};

class __declspec(align(16)) ImpOcclusionBuffer
{
public:
    void visualizeHull(QueryContext* context) const;
};

class ImpObjectDistanceParams
{
    float unk00;
};

// Takes what a query finds and writes it to the lists and buffers of the game.
class VisibilityResult
{
public:
    VisibilityResult(QueryContext& context, const Visibility& visibility, const Transformer& transformer, bool isPortalQuery);    // names of the parameters guessed
    ~VisibilityResult();

private:
    void* unk00[14];
};

// The normal portal query.
class PortalCuller
{
public:
    PortalCuller(QueryContext* context, Transformer* transformer, float accurateOcclusionThreshold, const ImpObjectDistanceParams* distanceParams, int unk5, int unk6);
    ~PortalCuller();

    Query::ErrorCode execute(VisibilityResult& result, bool useObjects, bool ignoreCameraPosition, const AABB& startBounds, int startCell);

private:
    unsigned char unk0000[0x1ca0];
};

// The slow and exact one.
class PortalRayTracer
{
public:
    PortalRayTracer(QueryContext* context, const Vector3& cameraPos, const ImpObjectDistanceParams* distanceParams, Transformer* transformer);
    ~PortalRayTracer();

    Query::ErrorCode execute(VisibilityResult& result);

private:
    unsigned char unk0000[0x11a0];
};
}
