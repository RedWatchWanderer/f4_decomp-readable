// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFaceGenAnimationData.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <limits.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <vector>

// @f4 0x140687b90
namespace ns_BSFaceGenUtils_LoadFaceGenGeometry {
class NiObjectNET : public NiRefObject {
public:
    void RemoveAllControllers();
    void RemoveAllExtraData();
};

class NiUpdateData {
public:
    float time;
    void* camera;
    void* context;
    unsigned int flags;
    NiUpdateData() : time(0.0f), camera(0), context(0), flags(0) {}
};

class BSGeometry;
namespace BSSkin {
class Instance {
public:
    unsigned char pad[0x48];
    BSGeometry* geometry;
};
}

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad10[0x108 - 0x10];
    struct Flags {
        enum { SelectiveUpdate = 2 };
        uint64_t bits;
        void Set(uint64_t mask) { bits |= mask; }
    } flags;
    void Update(NiUpdateData&);
};

class BSGeometry : public NiAVObject {
public:
    unsigned char pad110[0x140 - 0x110];
    BSSkin::Instance* skinInstance;
};

class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {};

template<class T> class NiPointer {
    // Q14: pass the pointee by value for the shared release path.
    static void Release(T* object) { if (object) object->DecRefCount(); }
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

namespace BSResource { enum ErrorCode; }
namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        uint64_t options;
        unsigned char loadFlags : 6;
        ArgsType() : options(0), loadFlags(0x2e) {}
    };
};
BSResource::ErrorCode Demand(const char*, NiPointer<NiNode>&, const DBTraits::ArgsType&);
}

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140687b90
bool LoadFaceGenGeometry(NiPointer<BSTriShape>& aspReturnMesh, const char* apNIFFilename)
{
    bool success = true;
    NiPointer<NiNode> pn;
    BSModelDB::Demand(apNIFFilename, pn, BSModelDB::DBTraits::ArgsType());
    if (pn) {
        if (aspReturnMesh) {
            aspReturnMesh->RemoveAllControllers();
            aspReturnMesh->RemoveAllExtraData();
            if (aspReturnMesh->skinInstance)
                aspReturnMesh->skinInstance->geometry = aspReturnMesh;
            aspReturnMesh->flags.Set(NiAVObject::Flags::SelectiveUpdate);
        } else {
            success = false;
        }
        NiUpdateData updateData;
        pn->Update(updateData);
    } else {
        success = false;
    }
    return success;
}
}
}   // namespace ns_BSFaceGenUtils_LoadFaceGenGeometry

// @f4 0x140688a50
namespace ns_BSFaceGenUtils_BlendFaceCoord {

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS_2;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern const char string_468[];
void fr2Assert_char_int(const char*, int);

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
} // namespace std
struct FloatVector : std::_Container_base0
{
    typedef const float* const_iterator;
    float* first;
    float* finish;
    float* limit;

    FloatVector() : first(0), finish(0), limit(0)
    {
    }
    ~FloatVector()
    {
        if (first)
        {
            _Orphan_all();
            float* storage = first;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            first = 0;
            finish = 0;
            limit = 0;
        }
    }
    const float* begin() const
    {
        return first;
    }
    const float* end() const
    {
        return finish;
    }
    size_t size() const
    {
        return finish - first;
    }
    float* data()
    {
        return first;
    }
    const float* data() const
    {
        return first;
    }
};
void std_vector_float_std_allocator_float_resize(FloatVector*, size_t);

struct FaceMemoryScope
{
    unsigned previous;
    FaceMemoryScope() : previous(etMemContextS_2)
    {
        etMemContextS_2 = 77;
    }
    ~FaceMemoryScope()
    {
        etMemContextS_2 = previous;
    }
};

struct FaceMatrix
{
    FloatVector data;
    unsigned rows, cols;

    FaceMatrix(unsigned r, unsigned c) : rows(r), cols(c)
    {
        std_vector_float_std_allocator_float_resize(&data, rows * cols);
    }
    // Q14: cols is zeroed first and both sizes are assigned in the body, kept for the bytes
    FaceMatrix(const FaceMatrix& other) : cols(0)
    {
        rows = other.rows;
        cols = other.cols;
        FaceMemoryScope scope;
        std_vector_float_std_allocator_float_resize(&data, rows * cols);
        if (data.size() && other.data.size())
            memcpy(data.data(), other.data.data(), sizeof(float) * (cols * rows));
    }

    FaceMatrix operator+(const FaceMatrix& rhs) const
    {
        const FaceMatrix& lhs = *this;
        if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
            fr2Assert_char_int(string_468, 372);
        FaceMatrix sum(lhs.rows, lhs.cols);
        float* out = sum.data.data();
        const float* addend = rhs.data.data();
        for (FloatVector::const_iterator it = lhs.data.begin(); it != lhs.data.end(); ++it)
            *out++ = *it + *addend++;
        return sum;
    }
    FaceMatrix& operator=(const FaceMatrix& src)
    {
        if (this != &src)
        {
            rows = src.rows;
            cols = src.cols;
            std_vector_float_std_allocator_float_resize(&data, rows * cols);
            memcpy(data.data(), src.data.data(), sizeof(float) * (rows * cols));
        }
        return *this;
    }
    void SetSize(const FaceMatrix& source)
    {
        SetSize(source.rows, source.cols);
    }
    void SetSize(int r, int c)
    {
        rows = r;
        cols = c;
        std_vector_float_std_allocator_float_resize(&data, r * c);
    }
};
static_assert(sizeof(FloatVector) == 24 && sizeof(FaceMatrix) == 32, "matrix layout");
FaceMatrix operator*(float scale, const FaceMatrix& matrix)
{
    FaceMatrix result(matrix.rows, matrix.cols);
    const float* source = matrix.data.begin();
    float* dest = result.data.data();
    for (; source != matrix.data.end(); ++source)
        *dest++ = scale * *source;
    return result;
}
struct FaceCoordinates
{
    FaceMatrix matrices[2][2];
};
void BSFaceGenUtils_BlendFaceCoord(float weight, const FaceCoordinates& left, const FaceCoordinates& right,
                   FaceCoordinates& result, bool keepSecondGroup)
{
    for (ptrdiff_t group = 0; group < 2; ++group)
    {
        for (ptrdiff_t part = 0; part < 2; ++part)
        {
            if (!left.matrices[group][part].rows || !left.matrices[group][part].cols)
            {
                result.matrices[group][part].SetSize(0, 0);
                continue;
            }
            result.matrices[group][part].SetSize(left.matrices[group][part]);
            if (group == 1 && keepSecondGroup)
            {
                result.matrices[1][part] = left.matrices[1][part];
            }
            else
            {
                result.matrices[group][part] =
                    (1.0f - weight) * left.matrices[group][part] + weight * right.matrices[group][part];
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_BlendFaceCoord

// @f4 0x140689260
namespace ns_BSFaceGenUtils_LoadRawTextureBuffer {
class BSEventFlag;
class BSFixedString;

// src: PDB 1.10.155 (class, members, methods, virtual slots and parameter names of the stream stand-ins)
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum SeekMode
    {
    };
    class Location;
    class AsyncStream;
    class ICacheDriveOp;
    struct Info;
}

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr)
    {
        if (apPtr)
            apPtr->DecRef();
    }
};

// src: PDB 1.10.155 (the Acquire body over the stream's IncRef)
template <class T>
T* BSTSmartPointerIntrusiveRefCount<T>::Acquire(T* apPtr)
{
    if (apPtr)
        apPtr->IncRef();
    return apPtr;
}

// src: PDB 1.10.155 (class template BSTSmartPointer, member pPtr, the copy constructor, the destructor, operator-> and operator bool)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefManager<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155 (class StreamBase, uiTotalSize and uiFlags at their offsets, the virtual slots, Open, Close, the accessors and the reference count and flag helpers; the size, 0x10)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);

        ErrorCode Open(bool abBuffered, bool abFullReadHint)
        {
            if (abBuffered)
                OrUserFlags(0x2);
            if (abFullReadHint)
                OrUserFlags(0x8);
            return DoOpen();
        }

        void Close()
        {
            AndUserFlags(0xfffffff1);
            DoClose();
        }

        unsigned int QTotalSize() const { return uiTotalSize; }
        unsigned int QFlags() const { return uiFlags; }
        unsigned int QWritable() const { return uiFlags & 1; }

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            unsigned int uiRefCount = uiNewFlags & 0xFFFFF000;
            if (uiRefCount == 0)
                delete this;
            return uiRefCount;
        }

        void OrUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags | auiMask, uiOldFlags) != uiOldFlags);
        }

        void AndUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags & auiMask, uiOldFlags) != uiOldFlags);
        }

    protected:
        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (class Stream, its base, the virtual slots with their parameters and Read; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
        virtual ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoSeek(__int64, SeekMode, unsigned __int64&) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, BSEventFlag*) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, BSEventFlag*) const;
        virtual ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString&) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp>&, const char*) const;
        virtual bool DoGetIsFromArchive() const;

        ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
        {
            return DoRead(apBuffer, auiBytes, auiRead);
        }
    };

    ErrorCode GetOrCreateStream(const char* apFilename, BSTSmartPointer<Stream>& arspStream, bool abNoWait, Location* apLocation);
}

// src: PC_PDB_2019 0x140689260 (function name, parameters and locals)
namespace BSFaceGenUtils
{
void LoadRawTextureBuffer(char* apBuffer, char* apFilename, unsigned int auiWidth, unsigned int auiHeight, unsigned int auiHeaderSize)
{
    if (apBuffer == 0)
        return;
    unsigned int uiRequestedSize = auiHeaderSize + auiWidth * auiHeight * 3;
    BSTSmartPointer<BSResource::Stream> spmyStream;
    unsigned __int64 uiread;
    BSResource::GetOrCreateStream(apFilename, spmyStream, false, 0);
    if (spmyStream && spmyStream->Open(false, true) == BSResource::EC_NONE)
    {
        unsigned __int64 uiTotalSize = spmyStream->QTotalSize(); // Q14: the stream total size, kept for the bytes (the PDB lists no such local; read at its two uses instead, the target DIFFERs)
        if (uiTotalSize <= uiRequestedSize + 0x104 && !spmyStream->QWritable())
            spmyStream->Read(apBuffer, uiTotalSize, uiread);
        spmyStream->Close();
    }
}
}
}   // namespace ns_BSFaceGenUtils_LoadRawTextureBuffer

// @f4 0x140689710
namespace ns_BSFaceGenUtils_RemoveSkinInstances {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern const NiPoint3 NiPoint3_ZERO_2; // Zero translation.

class NiBound {
public:
    void ComputeFromData(int count, const NiPoint3* points);

    NiPoint3 center;
    float radius;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), context(nullptr), state(0), updateState(0) {}

    float time;
    void* context;
    union {
        uint64_t state;
        struct {
            unsigned int flags;
            unsigned int geometryCount;
        } traversal;
    };
    unsigned int updateState;
};

namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;

class TriShape {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    uint64_t vertexDesc;
    VertexBuffer* vertexBuffer;
    IndexBuffer* indexBuffer;
    const void* rawVertexData;
    const uint16_t* rawIndexData;
};

class Renderer {
public:
    void IncRef(IndexBuffer* buffer);
    void IncRef(VertexBuffer* buffer);
};

namespace Utility {
void ConvertHALFToNiPoint3Stream(const uint16_t* input, NiPoint3* output, unsigned int count, unsigned int stride);
}
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSSkin {
class Instance;
}

class BSShaderProperty {
public:
    enum { kSkinned = 1 };
    void SetFlag(unsigned int flag, bool enable);
};

class NiAVObject;
class BSGeometry;
class BSDynamicTriShape;

struct SceneObjectDispatch {
    void (*objectMethods[10])();
    BSGeometry* (*asGeometry)(NiAVObject*);
    BSDynamicTriShape* (*asDynamicTriShape)(NiAVObject*);
    void (*sceneMethods[39])();
    void (*updateWorldBound)(NiAVObject*);
};

class NiAVObject {
public:
    BSGeometry* AsGeometry() { return dispatch->asGeometry(this); }
    BSDynamicTriShape* AsDynamicTriShape() { return dispatch->asDynamicTriShape(this); }
    void UpdateWorldBound() { dispatch->updateWorldBound(this); }
    void Update(NiUpdateData& data);

    const SceneObjectDispatch* dispatch;
    char namedObjectAndLocalRotation[0x58];
    NiPoint3 localTranslation;
    char localScaleAndSceneState[0xb4];
};

struct SceneChildArray {
    const void* dispatch;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growth;
};

class BSFaceGenNiNode : public NiAVObject {
public:
    SceneChildArray children;
};

class BSGeometry : public NiAVObject {
public:
    void SetSkinInstance(BSSkin::Instance* skin);
    uint64_t GetVertexDesc() const;

    NiBound modelBound;
    const void* effectProperty;
    BSShaderProperty* shaderProperty;
    BSSkin::Instance* skinInstance;
    BSGraphics::TriShape* rendererData;
    uint64_t vertexDesc;
};

class BSDynamicTriShape : public BSGeometry {
public:
    uint32_t triangleCount;
    char shapeData[8];
    uint16_t vertexCount;
};

void BSGeometry_SetRendererData(BSGeometry* geometry, BSGraphics::TriShape* data); // Sets renderer data and synchronizes its descriptor.
void BSGeometry_SetVertexDesc(BSGeometry* geometry, uint64_t vertexDesc); // Sets the geometry and renderer vertex descriptors.
void* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* shape); // Locks and returns the dynamic vertex data.

namespace BSFaceGenUtils {
// src: shared symbol map
void RemoveSkinInstances(BSFaceGenNiNode* faceNode)
{
    const uint64_t skinnedVertexFlag = UINT64_C(1) << 50;
    for (unsigned int index = 0; index < faceNode->children.size; ++index) {
        NiAVObject* child = faceNode->children.data[index];
        if (!child) {
            continue;
        }
        BSGeometry* geometry = child->AsGeometry();
        if (!geometry) {
            continue;
        }

        if (geometry->skinInstance) {
            geometry->SetSkinInstance(nullptr);
            geometry->shaderProperty->SetFlag(BSShaderProperty::kSkinned, false);

            const BSGraphics::TriShape* oldData = geometry->rendererData;
            BSGraphics::TriShape* newData = new BSGraphics::TriShape(*oldData);
            BSGraphics_gRenderer.IncRef(newData->indexBuffer);
            BSGraphics_gRenderer.IncRef(newData->vertexBuffer);
            BSGeometry_SetRendererData(geometry, nullptr);
            BSGeometry_SetRendererData(geometry, newData);
            BSGeometry_SetVertexDesc(geometry, geometry->GetVertexDesc() & ~skinnedVertexFlag);
        }

        if (BSDynamicTriShape* shape = geometry->AsDynamicTriShape()) {
            const uint16_t* vertices = static_cast<const uint16_t*>(BSDynamicTriShape_LockDynamicDataForRead(shape));
            const unsigned int stride = static_cast<unsigned int>(shape->vertexDesc >> 2) & 0x3c;
            MemoryManager::AutoScrapBuffer scratch(sizeof(NiPoint3) * shape->vertexCount, 8);
            NiPoint3* points = static_cast<NiPoint3*>(scratch.buffer);
            BSGraphics::Utility::ConvertHALFToNiPoint3Stream(vertices, points, shape->vertexCount, stride);
            shape->modelBound.ComputeFromData(shape->vertexCount, points);
        }

        geometry->localTranslation.x = NiPoint3_ZERO_2.x;
        geometry->localTranslation.y = NiPoint3_ZERO_2.y;
        geometry->localTranslation.z = NiPoint3_ZERO_2.z;
        geometry->UpdateWorldBound();
        NiUpdateData updateData;
        geometry->Update(updateData);
    }
}
}
}   // namespace ns_BSFaceGenUtils_RemoveSkinInstances

// @f4 0x1406899a0
namespace ns_BSFaceGenUtils_GenerateFaceCustomizationForNPC {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct JobProgress;
bool BSTextureArray_StaticTexture_PollLoadSlices(JobProgress* progress);

struct JobState
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;
};

// The four progress counters and the state the job waits on.
struct JobTasks
{
    JobProgress* entries[4];
    JobState* state;

    void Clear()
    {
        entries[0] = 0;
        entries[1] = 0;
        entries[2] = 0;
        entries[3] = 0;
        state = 0;
    }
};

struct Job
{
    long refCount;
    JobTasks tasks;
    uint32_t unk30;
    uint8_t data[0x200];
    uint32_t unk234;

    bool IsPending() const
    {
        bool pending = false;
        if (tasks.state)
        {
            uint32_t value = tasks.state->flags & 0x70000000;
            pending = value == 0x10000000 || value == 0x20000000;
        }
        return pending;
    }

    bool IsComplete() const
    {
        bool complete = !IsPending();
        for (uint32_t i = 0; i < 4 && complete; ++i)
        {
            if (tasks.entries[i])
                complete &= BSTextureArray_StaticTexture_PollLoadSlices(tasks.entries[i]);
        }
        return complete;
    }
};

void BSFaceGenUtils_FaceGenData_Reset(Job* job);
void BSFaceGenUtils_FaceGenData_dtor(Job* job);
bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(void* owner, void* source, Job* job, void* buffer, uint32_t mode, bool immediate);
void BSFaceGenUtils_RenderFaceCustomizationTextures(Job* job, void* buffer);

// Back-off used while polling: yield for the first 10000 tries, then sleep.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
};

struct ScrapBuffer
{
    void* data;
};

ScrapBuffer* MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScrapBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);

struct JobPointer
{
    Job* object;

    JobPointer(Job* job) : object(job)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    ~JobPointer()
    {
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
            {
                BSFaceGenUtils_FaceGenData_dtor(object);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(object, false);
            }
        }
    }
};

bool BSFaceGenUtils_GenerateFaceCustomizationForNPC(void* owner, void* source, Job* existing, bool immediate)
{
    JobPointer job(existing);
    if (!existing)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        Job* created = static_cast<Job*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(Job), 0, false));
        if (created)
        {
            created->refCount = 0;
            created->tasks.Clear();
            created->unk30 = 0;
            created->unk234 = 0;
            BSFaceGenUtils_FaceGenData_Reset(created);
            _InterlockedIncrement(&created->refCount);
            job.object = created;
        }
    }
    ScrapBuffer buffer;
    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&buffer, 0x1400, 8);
    bool result = BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(owner, source, job.object, buffer.data, 0, immediate);
    if (result)
    {
        SpinWait wait = {0};
        while (!job.object->IsComplete())
            wait.Wait();
        BSFaceGenUtils_RenderFaceCustomizationTextures(job.object, buffer.data);
    }
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
    return result;
}
}   // namespace ns_BSFaceGenUtils_GenerateFaceCustomizationForNPC

// @f4 0x14068aae0
namespace ns_BSFaceGenUtils_RenderFaceCustomizationTextures {
namespace BSGraphics {
class Texture;
class Renderer;

enum SetRenderTargetMode {
    kClear = 0,
    kPreserve = 3,
};

class RenderTargetManager {
public:
    void AcquireRenderTarget(int target);
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetCurrentViewportForceToRenderTargetDimensions();
};
}  // namespace BSGraphics

class NiTexture {
public:
    uint8_t textureState[0x38];
    BSGraphics::Texture* rendererTexture;
};

namespace BSTextureArray {
class StaticTexture : public NiTexture {};
}  // namespace BSTextureArray

class BSGeometry;
class BSLight;
class BSShaderProperty;

class BSShader {
public:
    uint8_t shaderState[0x120];
    BSGeometry* fullscreenGeometry;
};

class BSShaderManager {
public:
    static BSShader* GetShader(int shaderID);
};

class BSRenderPass {
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry,
                 unsigned int technique, unsigned char lightCount, BSLight** lights);
    ~BSRenderPass();

    char* commandBuffer;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    uint8_t geometryState[0x10];
    BSLight** lights;
    BSRenderPass* next;
    uint8_t passState[8];
    unsigned int technique;
    uint8_t geometryType;
    uint8_t passFlags;
    uint8_t lodMode;
    uint8_t renderFlags;
    uint8_t lightCount;
};

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass* pass, unsigned int technique, bool alphaTest);
    static void EndPass();
};

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Renderer BSGraphics_gRenderer;
void BSGraphics_Renderer_Lock(BSGraphics::Renderer* renderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* renderer);

namespace BSFaceGenUtils {
namespace {
const int kMaxTintLayers = 128;
const int kFaceCustomizationGeometryShader = 11;
const int kFaceTargetFirst = 16;
const int kFaceTargetSecond = 17;
const int kFaceTargetThird = 18;
const int kNoRenderTarget = -1;

struct TintColor {
    float red;
    float green;
    float blue;
    float alpha;
};

struct TintTextureSlices {
    uint32_t indices[4];
};

inline BSGraphics::Texture* GetRendererTexture(const NiTexture* texture) {
    if (texture) {
        return texture->rendererTexture;
    }
    return nullptr;
}
}  // namespace

struct FaceTextureEntry {
    uint8_t resourceState[0x20];
    NiTexture* texture;
};

class FaceGenData {
public:
    uint32_t refCount;
    BSTextureArray::StaticTexture* textureArrays[4];
    FaceTextureEntry* detailTexture;
    uint32_t tintLayerCount;
    uint32_t layerGenerations[kMaxTintLayers];
    uint32_t updateGeneration;
};

extern BSShader* BSFaceCustomizationShader_pInstance;
extern BSGraphics::Texture* BSFaceCustomizationShader_pmaskTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_pdiffuseTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_pnormalTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_psmoothspecTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_pColorLookupTex;
extern uint32_t BSFaceCustomizationShader_uiTextureCount;
extern uint32_t* BSFaceCustomizationShader_uiTextureFlags;
extern TintColor* BSFaceCustomizationShader_fTintColors;
extern float* BSFaceCustomizationShader_fBlendMult;
extern TintTextureSlices* BSFaceCustomizationShader_uiMapIndices;

// src: PC_PDB_2019 0x14068aae0
void RenderFaceCustomizationTextures(const FaceGenData& face, void* tintBuffer) {
    uint8_t* cursor = static_cast<uint8_t*>(tintBuffer);
    BSFaceCustomizationShader_uiTextureFlags = reinterpret_cast<uint32_t*>(cursor);
    cursor += kMaxTintLayers * sizeof(uint32_t);
    BSFaceCustomizationShader_fTintColors = reinterpret_cast<TintColor*>(cursor);
    cursor += kMaxTintLayers * sizeof(TintColor);
    BSFaceCustomizationShader_fBlendMult = reinterpret_cast<float*>(cursor);
    cursor += kMaxTintLayers * sizeof(float);
    BSFaceCustomizationShader_uiMapIndices = reinterpret_cast<TintTextureSlices*>(cursor);

    BSFaceCustomizationShader_pmaskTexA = GetRendererTexture(face.textureArrays[0]);
    BSFaceCustomizationShader_pdiffuseTexA = GetRendererTexture(face.textureArrays[1]);
    BSFaceCustomizationShader_pnormalTexA = GetRendererTexture(face.textureArrays[2]);
    BSFaceCustomizationShader_psmoothspecTexA = GetRendererTexture(face.textureArrays[3]);
    BSFaceCustomizationShader_uiTextureCount = face.tintLayerCount;
    if (face.detailTexture && face.detailTexture->texture) {
        BSFaceCustomizationShader_pColorLookupTex = face.detailTexture->texture->rendererTexture;
    } else {
        BSFaceCustomizationShader_pColorLookupTex = nullptr;
    }

    BSGraphics_gRenderTargetManager.AcquireRenderTarget(kFaceTargetFirst);
    BSGraphics_gRenderTargetManager.AcquireRenderTarget(kFaceTargetSecond);
    BSGraphics_gRenderTargetManager.AcquireRenderTarget(kFaceTargetThird);

    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, kFaceTargetFirst, BSGraphics::kClear);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, kFaceTargetSecond, BSGraphics::kClear);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, kFaceTargetThird, BSGraphics::kClear);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::kPreserve, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    BSGeometry* geometry = BSShaderManager::GetShader(kFaceCustomizationGeometryShader)->fullscreenGeometry;
    BSRenderPass pass(BSFaceCustomizationShader_pInstance, nullptr, geometry, 0, 0, nullptr);
    pass.lodMode = 0;
    BSBatchRenderer::RenderPassImmediately(&pass, pass.technique, false);
    BSBatchRenderer::EndPass();

    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, kNoRenderTarget, BSGraphics::kPreserve);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, kNoRenderTarget, BSGraphics::kPreserve);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, kNoRenderTarget, BSGraphics::kPreserve);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}  // namespace BSFaceGenUtils
}   // namespace ns_BSFaceGenUtils_RenderFaceCustomizationTextures

// @f4 0x14068b3b0
namespace ns_BSFaceGenUtils_BuildHeadNodeForNPC {
class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aspObject)
    {
        if (m_pObject != aspObject.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = aspObject.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

struct NiPoint4 { float x, y, z, w; };   // field names are guesses
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class NiNode;
class NiCollisionObject;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // m_kWorldBound (NiBound), layout unknown
    uint64_t uiUnknownB8;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

void* AllocateDefaultAlignedBytes(size_t uiSize);

class BSFaceGenNiNode : public NiNode
{
public:
    void SetAnimationData(BSFaceGenAnimationData* apAnimData);

    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    unsigned int uiUnknown178;   // meaning unknown
    unsigned short usFlags;   // src: reasoned
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 256> > type;
};

template <class K, class V> struct BSTHashMapTraits {};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<K, V>, public Table<K, V>::type
{
};

extern const char BSTScatterTableKernel_deadbeef_38;   // the clone map's end-of-chain marker
extern const char BSTScatterTableKernel_deadbeef_39;   // the processed map's end-of-chain marker
extern unsigned int NiObjectNET_ms_eCopyType;   // default copy type
extern char NiObjectNET_ms_cAppendCharacter;   // default append character

// src: PC_PDB_2019 (class name); the field names are reasoned.
class NiCloningProcess
{
public:
    BSTHashMap<NiObject*, NiObject*, BSTDefaultScatterTable> kCloneMap;
    BSTHashMap<NiObject*, bool, BSTDefaultScatterTable> kProcessMap;
    unsigned int eCopyType;
    char cAppendChar;
    NiPoint3 kScale;
};

// src: reasoned; the actor base flags follow the base data component's vtable.
struct ACTOR_BASE_DATA
{
    unsigned int iActorBaseFlags;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    ACTOR_BASE_DATA actorData;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESNPC : public TESBoundObject, public TESActorBaseData
{
public:
    bool GetFaceGenGeomFileName(char* apBuffer) const;
};

namespace TESModelDB
{
    bool ExistsIn(const char* apName);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0   // src: reasoned
    };

    struct ID
    {
        ID(const char* apName);

        unsigned int uiFile;   // src: reasoned
        unsigned int uiExt;   // src: reasoned
        unsigned int uiDir;   // src: reasoned
    };

    struct DAP;

    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
    };

    template <class T> class EntryDB;
    template <class T, class D> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class U>
    class Entry : public EntryBase
    {
    public:
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        T data;   // src: reasoned
    };

    template <class T, class A, class P, unsigned int N> struct EntryCacheTraits {};
}

namespace BSModelDB
{
    struct DBTraits;

    // src: reasoned; the processed name follows a 260-character buffer.
    class NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();

        char acBuffer[260];
        const char* pName;
    };
}

namespace BSResource
{
    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
    typedef EntryCacheTraits<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs, DAP, 64> ModelCacheTraits;

    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T* apEntry);

        T* pEntry;
    };
}

typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSFaceGenUtils
{
    bool BuildHeadNodeForNPC(const TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned, ModelHandle& arhFaceGenGeomHandle);
}

namespace BSResource
{
    template <class Traits>
    class REntryCache
    {
        // the decorated name marks NoOpFunctor private static (CA), so this caller needs access
        friend bool BSFaceGenUtils::BuildHeadNodeForNPC(const TESNPC*, NiPointer<BSFaceGenNiNode>&, ModelHandle&);

    public:
        template <class F> ModelEntry* Acquire(const ID& arID, F& arFunctor);

    private:
        static void NoOpFunctor(const ModelEntry& arEntry);
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        uint64_t uiUnknown000[48];   // meaning unknown
        REntryCache<ModelCacheTraits> kCache;   // src: reasoned
    };
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_4;   // pinstance

// src: PC_PDB_2019 (lambda type name); captures by reference.
struct lambda_8fbaf7f885c1949773373430ed7e9b2c
{
    char (&filename)[260];
    NiPointer<NiNode>& pn;
    NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned;
    const TESNPC*& apNPC;
    bool& bfoundHead;
    bool& berror;
};

// src: PC_PDB_2019 (lambda type name)
struct lambda_2cbd58e2a8259cea535aa595cd425dc2
{
    // the closure constructor the compiler gives a lambda (it is passed as a temporary)
    lambda_2cbd58e2a8259cea535aa595cd425dc2(const TESNPC* apNPCValue, NiPointer<BSFaceGenNiNode>& aspOut, NiPointer<NiNode>& apn, lambda_8fbaf7f885c1949773373430ed7e9b2c& abuildNode)
        : apNPC(apNPCValue), aspOutNodeSkinned(aspOut), pn(apn), buildNode(abuildNode) {}

    const TESNPC* apNPC;
    NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned;
    NiPointer<NiNode>& pn;
    lambda_8fbaf7f885c1949773373430ed7e9b2c& buildNode;
};

void lambda_8fbaf7f8_operator_call(lambda_8fbaf7f885c1949773373430ed7e9b2c* apLambda);
bool BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2(BSResource::EntryDB<BSModelDB::DBTraits>* apDB, ModelHandle& arHandle, const lambda_2cbd58e2a8259cea535aa595cd425dc2& arCreate);
void NiPointer_BSFaceGenNiNode_operator_assign(NiPointer<BSFaceGenNiNode>* apPointer, NiObject* apObject);

// src: PC_PDB_2019 0x14068b3b0
bool BSFaceGenUtils::BuildHeadNodeForNPC(const TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned, ModelHandle& arhFaceGenGeomHandle)
{
    char filename[260];
    bool bfoundHead = false;
    if (apNPC->GetFaceGenGeomFileName(filename) && TESModelDB::ExistsIn(filename))
    {
        bool berror = false;
        NiPointer<NiNode> pn;
        lambda_8fbaf7f885c1949773373430ed7e9b2c buildNode = { filename, pn, aspOutNodeSkinned, apNPC, bfoundHead, berror };
        bool bbuildNow = (apNPC->actorData.iActorBaseFlags >> 5) & 1;   // src: reasoned
        if (!bbuildNow)
        {
            char processedfilename[260];
            FormatTextBuffer(processedfilename, 260, "%s.p", filename);
            BSModelDB::NameContext ctx(processedfilename);
            BSResource::ID id(ctx.pName);
            BSResource::ErrorCode eResult = static_cast<BSResource::ErrorCode>(8);
            BSResource::ModelEntry* pEntry = BSTSingletonSDMBase_pinstanceS_4->kCache.Acquire(id, BSResource::REntryCache<BSResource::ModelCacheTraits>::NoOpFunctor);
            if (pEntry)
            {
                if (arhFaceGenGeomHandle.pEntry == pEntry)
                    arhFaceGenGeomHandle = 0;
                eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
            }
            arhFaceGenGeomHandle = pEntry;
            if (eResult == BSResource::RC_OK
                || !BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2(BSTSingletonSDMBase_pinstanceS_4, arhFaceGenGeomHandle, lambda_2cbd58e2a8259cea535aa595cd425dc2(apNPC, aspOutNodeSkinned, pn, buildNode)))
            {
                pn = arhFaceGenGeomHandle.pEntry->data;
                if (pn->m_kChildren.m_usESize > 0)
                {
                    NiCloningProcess cloneData;
                    cloneData.kCloneMap.uiSize = 0;
                    cloneData.kCloneMap.uiFree = 0;
                    cloneData.kCloneMap.uiLastFree = 0;
                    cloneData.kCloneMap.pTerminator = (BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>*)&BSTScatterTableKernel_deadbeef_38;
                    cloneData.kCloneMap.pTable = 0;
                    cloneData.kProcessMap.uiSize = 0;
                    cloneData.kProcessMap.uiFree = 0;
                    cloneData.kProcessMap.uiLastFree = 0;
                    cloneData.kProcessMap.pTerminator = (BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>*)&BSTScatterTableKernel_deadbeef_39;
                    cloneData.kProcessMap.pTable = 0;
                    cloneData.eCopyType = NiObjectNET_ms_eCopyType;
                    cloneData.cAppendChar = NiObjectNET_ms_cAppendCharacter;
                    cloneData.kScale.x = cloneData.kScale.y = cloneData.kScale.z = 1.0f;
                    NiPointer_BSFaceGenNiNode_operator_assign(&aspOutNodeSkinned, pn->Clone(cloneData));
                    bool bnoAnimation = (apNPC->actorData.iActorBaseFlags >> 20) & 1;   // src: reasoned
                    if (aspOutNodeSkinned && !bnoAnimation)
                    {
                        aspOutNodeSkinned->SetAnimationData(new BSFaceGenAnimationData);
                        aspOutNodeSkinned->usFlags |= 4;
                    }
                }
                bfoundHead = true;
            }
        }
        else
        {
            lambda_8fbaf7f8_operator_call(&buildNode);
        }
    }
    return bfoundHead;
}
}   // namespace ns_BSFaceGenUtils_BuildHeadNodeForNPC

// @f4 0x14068bc70
namespace ns_BSFaceGenUtils_PrepareHeadGeometry {
// src: PC_PDB_2019 0x14068bc70

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class NiRTTI;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

class NiExtraData;
class BSGeometry;
class BSShaderMaterial;

class NiObjectNET : public NiRefObject {
public:
    bool AddExtraData(NiExtraData* apExtraData);
};

class BSShaderProperty : public NiRefObject {
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    char pad10[0x48];
    BSShaderMaterial* pMaterial;
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiAVObject : public NiObjectNET {
public:
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual BSGeometry* IsGeometry();
};

class BSGeometry : public NiAVObject {
public:
    char pad10[0x128];
    BSShaderProperty* pShaderProperty;
};

struct FffTriFileDataS;

struct BSFaceGenTriData {
    char pad00[0x10];
    char kData[0x48];
    void* pMorphs;
};

struct BSFaceGenMorphData {
    char pad00[0x20];
    BSFaceGenTriData* pTriData;
};

class BSFaceGenModelMeshData {
public:
    BSFaceGenModelMeshData();
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    void* pVTable;
    uint64_t uiRefCount;
    NiPointer<BSGeometry> spGeometry;
    BSFaceGenMorphData* pMorphData;
    uint64_t unk20;
};

class BSFaceGenModel {
public:
    BSFaceGenModel();
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    uint64_t unk00;
    uint64_t unk08;
    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    uint64_t unk18;
};

class BSFaceGenModelExtraData {
public:
    BSFaceGenModelExtraData(BSFaceGenModel* apModel);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    operator NiExtraData*() { return (NiExtraData*)this; }

    char pad00[0x420];
};

class BSFaceGenBaseMorphExtraData {
public:
    BSFaceGenBaseMorphExtraData(BSGeometry* apGeometry, const FffTriFileDataS& arData);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    operator NiExtraData*() { return (NiExtraData*)this; }

    char pad00[0x28];
};

class TESModel {
public:
    virtual ~TESModel();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const char* GetModel() const;

    char pad08[0x28];
};

class TESModelTri : public TESModel {
};

class BGSHeadPart {
public:
    char pad00[0xc8];
    TESModelTri MorphsA[3];
};

class TESNPC {
public:
    bool GetFlag20() const { return (uiFlags70 >> 20) & 1; }

    char pad00[0x70];
    uint32_t uiFlags70;
};

namespace BSFaceGenUtils {
    void LoadFaceGenMorphData(BSFaceGenModelMeshData* apMeshData, const char* apFileName, bool abFlag);
    void PrepareHeadGeometry(const TESNPC* apNPC, NiAVObject* apHeadGeometry, const BGSHeadPart* apHeadPart);
}

void BSFaceGenUtils::PrepareHeadGeometry(const TESNPC* apNPC, NiAVObject* apHeadGeometry, const BGSHeadPart* apHeadPart)
{
    BSGeometry* pGeometry = apHeadGeometry->IsGeometry();
    if (pGeometry) {
        BSFaceGenModel* pModel = new BSFaceGenModel();
        BSFaceGenModelMeshData* pMeshData = new BSFaceGenModelMeshData();
        pMeshData->spGeometry = pGeometry;
        if (!apNPC->GetFlag20()) {
            const TESModelTri* pMorph = &apHeadPart->MorphsA[1];
            if (pMorph)
                LoadFaceGenMorphData(pMeshData, pMorph->GetModel(), false);
            if (pMeshData->pMorphData && pMeshData->pMorphData->pTriData && pMeshData->pMorphData->pTriData->pMorphs) {
                BSFaceGenBaseMorphExtraData* pExtra = new BSFaceGenBaseMorphExtraData(pMeshData->spGeometry, *(const FffTriFileDataS*)pMeshData->pMorphData->pTriData->kData);
                if (pExtra)
                    apHeadGeometry->AddExtraData(*pExtra);
            }
        }
        pModel->spMeshData = pMeshData;
        apHeadGeometry->AddExtraData(*new BSFaceGenModelExtraData(pModel));
        BSShaderProperty* pProperty = pGeometry->pShaderProperty;
        if (pProperty && pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
            pProperty->SetMaterial(pProperty->pMaterial, true);
    }
}
}   // namespace ns_BSFaceGenUtils_PrepareHeadGeometry

// @f4 0x14068bfc0
namespace ns_BSFaceGenUtils_PrepareHeadPartForShaders {
// src: PDB 1.10.155 (class layouts and virtual methods)
class BSFixedString {
public:
    unsigned int QLength() const;
    const void* pData;
};

struct NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiTimeController;
class NiExtraDataContainer;
class NiUpdateData;
class PerformOpFunc;
class NiCollisionObject;
class NiAlphaProperty;
class NiProperty;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            const unsigned int count = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
            if (count == 0)
                object->DeleteThis();
        }
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

struct NiPoint2 {
    float x, y;
};

struct NiPoint4 {
    float x, y, z, w;
};

class NiColorA {
public:
    float r, g, b, a;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {};
class BSFaceGenNiNode : public NiNode {};

class NiProperty : public NiObjectNET {
public:
    virtual int Type();
    virtual void Update(NiUpdateData&);
};

class NiShadeProperty : public NiProperty {
public:
    virtual bool SetupGeometry(BSGeometry*);
};

extern void* AllocateDefaultAlignedBytes(size_t size);
extern void FreeDefaultAlignedAllocation(void* memory);

template <class T, class Base>
class NiTFlags {
public:
    T Flags;
};

class NiAlphaProperty : public NiProperty {
public:
    enum {
        SRC_BLEND_MASK = 0x1e,
        SRC_BLEND_POS = 1,
        DEST_BLEND_MASK = 0x1e0,
        DEST_BLEND_POS = 5,
        TEST_ENABLE_MASK = 0x200
    };
    enum AlphaFunction {
        ALPHA_SRCALPHA = 6,
        ALPHA_INVSRCALPHA = 7
    };

    void SetSrcBlendMode(AlphaFunction mode)
    {
        SetField(mode, SRC_BLEND_MASK, SRC_BLEND_POS);
    }

    void SetDestBlendMode(AlphaFunction mode)
    {
        SetField(mode, DEST_BLEND_MASK, DEST_BLEND_POS);
    }

    void SetAlphaTesting(bool enabled)
    {
        if (enabled)
            m_uFlags.Flags |= TEST_ENABLE_MASK;
        else
            m_uFlags.Flags &= ~TEST_ENABLE_MASK;
    }

    void SetField(unsigned short value, unsigned short mask, unsigned short position)
    {
        m_uFlags.Flags = (m_uFlags.Flags & ~mask) | (value << position);
    }

    NiAlphaProperty();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

class BSEffectShaderData;
class BSShaderAccumulator;
class BSRenderPass;
class BSShaderMaterial;
class NiTexture;
class BSTextureSet;
class BSShaderProperty;

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create();
    virtual void CopyMembers(const BSShaderMaterial*);
    virtual unsigned int ComputeCRC32(unsigned int, bool);
    virtual BSShaderMaterial* GetDefault();
    virtual unsigned int GetFeature() const;

    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

class NiColor {
public:
    float r, g, b;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    NiColor kSpecularColor;
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    unsigned int eTextureClampMode;
    NiPointer<BSTextureSet> spTextureSet;
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;
    unsigned int LoadTextureSetLock;
};

class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase {
public:
    NiColorA kTintColor;
};

class BSShaderProperty : public NiShadeProperty {
public:
    struct RenderPassArray {
        BSRenderPass* pPassList;
    };
    class ForEachVisitor;
    enum EShaderPropertyFlag {
        BSSP_FLAG_FACE = 10,
        BSSP_FLAG_ALPHA_TEST = 57
    };
    enum TextureTypeEnum {
        TEXTYPE_NORMAL = 1,
        TEXTYPE_SMOOTHSPEC = 7
    };

    virtual RenderPassArray* GetRenderPasses(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry*);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty*);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha();
    virtual const BSFixedString& GetRootName();
    virtual int ForEachTexture(ForEachVisitor&);
    virtual int QShader();
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture();
    virtual RenderPassArray* GetWaterFogPassList(BSGeometry*);
    virtual bool AcceptsEffectData();
    virtual void PrecacheTextures();

    void SetFlag(unsigned int flag, bool enabled);
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSLightingShaderProperty : public BSShaderProperty {};
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;

class TESForm;
class TESFileArray;
class TESConditionItem;
class BGSMaterialSwap;
class BGSTextureSet;
class BGSListForm;

namespace BSResource {
struct ID;
}

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
};

class TESForm : public BaseFormComponent {
public:
    struct TESFileContainer {
        const TESFileArray* pArray;
    } SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent {
public:
    const void* strFullName;
};

class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESModelTri : public TESModel {};

class TESCondition {
public:
    TESConditionItem* pHead;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BGSColorForm : public TESForm, public TESFullName {
public:
    enum { UseRemappingIndex = 1 << 1 };
    float fRemappingIndex;
    TESCondition Conditions;
    unsigned int uiFlags;
};

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    enum HeadPartType { HeadPartFace = 1 };
    enum {
        ClearFaceShaderFlag = 1 << 4,
        UseBodyTextureSet = 1 << 5
    };
    char cFlags;
    HeadPartType eType;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> ExtraParts;
    BGSTextureSet* pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    BGSColorForm* pColorForm;
    BGSListForm* pValidRaces;
    TESCondition ChargenConditions;
    BSFixedString cFormEditorID;
};

class TESNPC;
class TESRace;
class TESObjectARMO;
class TESLevItem;
class BGSVoiceType;
class TESGlobal;
class TESPackage;
class BGSLocationRefType;
class BGSTerminal;
class TESClass;
class ContainerObject;
class DestructibleObjectData;
class BGSAttackDataMap;
class BGSKeyword;
class BGSTransform;
class BGSBodyPartData;
class BGSMaterialType;
class BGSArtObject;
class BGSSoundDescriptorForm;
class ActorValueInfo;
class TESObjectWEAP;
class TESQuest;
class BGSMovementType;
class BGSExplosion;
class BGSDebris;
class BGSImpactDataSet;
class BGSEquipSlot;
namespace BGSCharacterTint {
class Entry;
}

enum SEX { SEX_NONE = -1, SEX_MALE, SEX_FEMALE, SEX_COUNT };

struct NiNPShortPoint3 {
    short x, y, z;
};

namespace BGSMod {
namespace Template {
class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> ItemA;
};
}
}

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESBoundObject : public TESForm {
public:
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin, BoundMax;
    } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct ACTOR_BASE_DATA {
    int iActorBaseFlags;
    short sXPValueOffset;
    unsigned short sLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    unsigned short usBaseDisposition;
    unsigned short sTemplateUseFlags;
    short sBleedoutOverride;
};

struct FACTION_RANK;

class TESActorBaseData : public BaseFormComponent {
public:
    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESSpellList : public BaseFormComponent {
public:
    class SpellData;
    SpellData* pSpellData;
};

struct AIDATA_GAME {
    unsigned int cAggression : 2;
    unsigned int cConfidence : 3;
    unsigned int cEnergy : 8;
    unsigned int cMorality : 2;
    unsigned int cUnused : 3;
    unsigned int cAssistance : 2;
    unsigned int bAggroRadius : 1;
    unsigned short uiAggroRadius[3];
    unsigned int bNoSlowApproach : 1;
};

class TESAIForm : public BaseFormComponent {
public:
    AIDATA_GAME AIData;
    BSSimpleList<TESPackage*> AIPackList;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;
};

class BGSSkinForm : public BaseFormComponent {
public:
    TESObjectARMO* pFormSkin;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSAttackDataForm : public BaseFormComponent {
public:
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

struct PerkRankData;

class BGSPerkRankArray : public BaseFormComponent {
public:
    PerkRankData* pPerksA;
    unsigned int uiPerkCount;
};

class BGSPropertySheet : public BaseFormComponent {
public:
    struct Property;
    BSTArray<Property, BSTArrayHeapAllocator>* pProperties;
};

class TESActorBase : public TESBoundObject, public TESActorBaseData, public TESContainer,
                     public TESSpellList, public TESAIForm, public TESFullName,
                     public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm,
                     public BGSPerkRankArray, public BGSPropertySheet {};

class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};

class BGSOverridePackCollection : public BaseFormComponent {
public:
    BGSListForm* pSpectatorOverRidePackList;
    BGSListForm* pObserveCorpseOverRidePackList;
    BGSListForm* pGuardWarnOverRidePackList;
    BGSListForm* pEnterCombatOverRidePackList;
    BGSListForm* pFollowerCommandPackList;
    BGSListForm* pElevatorOverRidePackList;
};

class BGSForcedLocRefType : public BaseFormComponent {
public:
    BGSLocationRefType* pForcedType;
};

class BGSNativeTerminalForm : public BaseFormComponent {
public:
    BGSTerminal* pTerminal;
};

struct MenuOpenCloseEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <int Type>
struct BGSTypedKeywordValue;

template <int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};

struct NPC_DATA {
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
};

class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection,
               public BGSForcedLocRefType, public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;
        BGSColorForm* pFacialHairColor;
        BGSTextureSet* pFaceDetails;
    };

    SEX GetSex();
    const BGSColorForm* GetHairColor() const;
    BGSTextureSet* GetBodyTextureSet() const;
    void CalculateBodyTintColor(NiColorA&, BGSCharacterTint::Entry*, bool, bool);

    BGSAttachParentArray AttachParents;
    NPC_DATA data;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int DescriptionText;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    unsigned int iBipedObjectSlots;
};

class BGSPreloadable : public BaseFormComponent {};
class BGSTextureModel : public TESModel {};
class BGSBehaviorGraphModel : public TESModel {};

struct RACE_DATA {
    float fHeight[SEX_COUNT];
    NiPoint3 kWeight[SEX_COUNT];
    int iFlags;
    float fAccelerate;
    float fDecelerate;
    int eRaceSize;
    int eHeadObject;
    int eHairObject;
    int eBeardObject;
    float fInjuredHealthPercent;
    int eShieldObject;
    int eBodyObject;
    float fAimAngleTolerance;
    float fFlightRadius;
    float fAngleAccelerate;
    float fAngleTolerance;
    unsigned int uiFlags2;
    NiPoint3 MountOffset;
    NiPoint3 DismountOffset;
    NiPoint3 MountCameraOffset;
    int ePipboyObject;
    short sXPValue;
    BGSExplosion* pOnCrippleExplosion;
    BGSDebris* pOnCrippleGenericDebris;
    BGSImpactDataSet* pOnCrippleImpactDataSet;
    float fOnCrippleGenericDebrisScale;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cOnCrippleDecalCount;
    BGSExplosion* pDismemberExplosion;
    BGSDebris* pDismemberGenericDebris;
    BGSImpactDataSet* pDismemberImpactDataSet;
    float fDismemberGenericDebrisScale;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    BGSExplosion* pExplosion;
    BGSDebris* pExplosionGenericDebris;
    BGSImpactDataSet* pExplosionImpactDataSet;
    float fExplosionGenericDebrisScale;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cExplosionDecalCount;
    BGSExplosion* pSubsegmentExplosion;
    float fMaxPitch;
    float fMaxRoll;
    float fDefaultHeadHeight;
};

struct EquipSlotData;
struct BSFaceGenRaceSliderEntry;

class FaceGenRaceSliders {
    struct Table {
        struct Kernel {
            struct Traits {};
            struct HashPolicy {};
            Traits traits;
            HashPolicy hashPolicy;
            unsigned int uiSize;
            unsigned int uiFree;
            unsigned int uiLastFree;
            BSFaceGenRaceSliderEntry* pTerminator;
        } kernel;
        struct ScatterHeapAllocator {} allocator;
        BSFaceGenRaceSliderEntry* pTable;
    };
    struct Traits {};
    Traits traits;
    Table table;
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm,
                public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    struct FaceRelatedData {
        struct TintGroups;
        TintGroups* pTintingTemplate;
        BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
    };
    struct MOVEMENT_SPEED_OVERRIDE;

    TESModel pSkeletonModel[SEX_COUNT];
    TESModel pSkeletonChargenModel[SEX_COUNT];
    RACE_DATA Data;
    float fClampFaceGeoValue;
    float fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[SEX_COUNT];
    BGSBehaviorGraphModel pBehaviorGraph[SEX_COUNT];
    BSFixedString pRootBehaviorGraphName[SEX_COUNT];
    BSFixedString pBehaviorGraphProjectName[SEX_COUNT];
    BGSVoiceType* pDefaultVoiceType[SEX_COUNT];
    BGSBodyPartData* pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
    BSFixedString cFormEditorID;
    BGSMaterialType* pBloodImpactMaterial;
    BGSArtObject* pDismemberBlood;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
    BGSSoundDescriptorForm* pCorpseOpenSound;
    BGSSoundDescriptorForm* pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> EquipSlotArray;
    unsigned int uiValidEquipTypes;
    TESObjectWEAP* pUnarmedWeapon;
    TESRace* pMorphRace;
    TESRace* pArmorParentRace;
    TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator> SpeedOverrideA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> pPhonemeTargetsA;
    FaceGenRaceSliders MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

class BSFaceGenModel : public NiRefObject {};
class BSFaceGenPendingHeadData;

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void*, bool);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char*, unsigned int*);
};

namespace BSFaceGenUtils {
class FaceGenData : public BSIntrusiveRefCounted {
public:
    ~FaceGenData();
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0) {
            ptr->~T();
            MemoryManager::GetSingleton()->Deallocate(ptr, false);
        }
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }

    T* pPtr;
};

class BSFaceGenManager;
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_24;

template <class T>
class BSTSingletonSDMOpStaticBuffer {};

template <class T, class Operation>
class BSTSDMTraits {};

template <class Traits, class Operation>
class BSTSingletonSDMBase : public Traits, public Operation {};

template <class T, template <class> class Operation>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Operation<T>>, Operation<T>> {};

class BSFaceGenManager : public BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void GetFaceGenModel(const char*, const char*, NiPointer<BSFaceGenModel>&, bool, bool, bool, const char*);
    void OverrideHeadPartTextures(BGSTextureSet*, BSLightingShaderProperty*, unsigned int, bool);
    void QueueCustomizationTexturesForNPC(TESNPC*, NiAVObject*, bool, bool, BSFaceGenPendingHeadData*,
                                          const BSTSmartPointer<BSFaceGenUtils::FaceGenData,
                                                                BSTSmartPointerIntrusiveRefCount>&);
    bool bCustomFaceGenerationDisabled;
};

static_assert(sizeof(NiAlphaProperty) == 0x30, "NiAlphaProperty size");
static_assert(offsetof(BSGeometry, spProperties) == 0x130, "BSGeometry properties");
static_assert(offsetof(BSLightingShaderProperty, pMaterial) == 0x58, "BSLightingShaderProperty material");
static_assert(offsetof(BSLightingShaderMaterialBase, fLookupScale) == 0xb8, "Lookup scale");
static_assert(offsetof(BSLightingShaderMaterialSkinTint, kTintColor) == 0xc0, "Skin tint");
static_assert(sizeof(TESForm) == 0x20, "TESForm size");
static_assert(offsetof(TESModel, cModel) == 0x8, "TESModel string");
static_assert(offsetof(BGSHeadPart, cFlags) == 0x70, "Head part flags");
static_assert(offsetof(BGSHeadPart, MorphsA) == 0xc8, "Head part morphs");
static_assert(offsetof(BGSHeadPart, cFormEditorID) == 0x170, "Head part editor ID");
static_assert(offsetof(BGSColorForm, uiFlags) == 0x40, "Color flags");
static_assert(offsetof(TESNPC, actorData) == 0x70, "NPC actor data");
static_assert(offsetof(TESNPC, pFormRace) == 0x1b8, "NPC race");
static_assert(offsetof(TESNPC, pHeadRelatedData) == 0x248, "NPC face data");
static_assert(offsetof(TESRace, pFaceRelatedData) == 0x698, "Race face data");
static_assert(offsetof(BSFaceGenManager, bCustomFaceGenerationDisabled) == 1, "Custom face generation flag");

namespace BSFaceGenUtils {

// src: PC_PDB_2019 0x14068bfc0
void PrepareHeadPartForShaders(BSFaceGenNiNode* apNode, BGSHeadPart* apHeadPart,
                               TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingHeadData)
{
    NiPointer<BSFaceGenModel> spmodelFG;
    if (!apHeadPart || !apHeadPart->cModel.QLength() || !apHeadPart->GetModel())
        return;

    BSFaceGenManager* manager = BSTSingletonSDMBase_pinstanceS_24;
    const char* morphModel = apHeadPart->MorphsA[1].GetModel();
    const char* model = apHeadPart->GetModel();
    manager->GetFaceGenModel(model, morphModel, spmodelFG, true, false, false, 0);
    if (!spmodelFG.m_pObject)
        return;

    NiAVObject* object = apNode->GetObjectByName(apHeadPart->cFormEditorID);
    if (!object)
        return;
    BSTriShape* geometry = object->IsTriShape();
    if (!geometry)
        return;
    NiProperty* property = geometry->spProperties[1].m_pObject;
    if (!property || property->GetRTTI() != &BSLightingShaderProperty_ms_RTTI)
        return;
    BSLightingShaderProperty* lighting = static_cast<BSLightingShaderProperty*>(property);

    BGSTextureSet* texture = 0;
    const bool isFace = apHeadPart->eType == BGSHeadPart::HeadPartFace;
    if (isFace && apNPC) {
        if (apNPC->pHeadRelatedData)
            texture = apNPC->pHeadRelatedData->pFaceDetails;
        if (!texture) {
            TESRace* race = apNPC->pFormRace;
            if (race) {
                TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[apNPC->GetSex()];
                if (faceData)
                    texture = faceData->pDefaultFaceDetailsTextureSet;
                else
                    texture = 0;
            } else {
                texture = 0;
            }
        }
        if ((static_cast<unsigned int>(apNPC->actorData.iActorBaseFlags) >> 24) & 1u) {
            lighting->SetFlag(BSShaderProperty::BSSP_FLAG_ALPHA_TEST, true);
            NiAlphaProperty* alpha = new NiAlphaProperty;
            alpha->SetAlphaTesting(true);
            alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
            alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            geometry->AttachProperty(alpha);
            geometry->UpdateShaderProperty();
        }
    }
    if ((static_cast<uint8_t>(static_cast<uint32_t>(apHeadPart->cFlags) >> 5) & 1) && apNPC)
        texture = apNPC->GetBodyTextureSet();
    if (!texture)
        texture = apHeadPart->pTextureSet;

    BSLightingShaderMaterialBase* material = static_cast<BSLightingShaderMaterialBase*>(lighting->pMaterial);
    unsigned int feature = 0;
    if (material)
        feature = material->GetFeature();
    const BGSColorForm* hairColor = apHeadPart->pColorForm;
    if (!hairColor && apNPC)
        hairColor = apNPC->GetHairColor();
    if (hairColor && (hairColor->uiFlags & BGSColorForm::UseRemappingIndex) > 0) {
        if (material)
            material->fLookupScale = hairColor->fRemappingIndex;
        geometry->UpdateShaderProperty();
    }

    enum { FaceMaterial = 4, SkinTintMaterial = 5 };
    switch (feature) {
    case FaceMaterial:
        if (isFace) {
            if (!BSTSingletonSDMBase_pinstanceS_24->bCustomFaceGenerationDisabled) {
                BSTSingletonSDMBase_pinstanceS_24->QueueCustomizationTexturesForNPC(
                    apNPC, geometry, false, true, apPendingHeadData,
                    BSTSmartPointer<FaceGenData, BSTSmartPointerIntrusiveRefCount>());
            } else {
                const unsigned int allTextureSlots = 0xffffffffu;
                BSTSingletonSDMBase_pinstanceS_24->OverrideHeadPartTextures(texture, lighting, allTextureSlots, false);
            }
        } else if (static_cast<uint8_t>(static_cast<uint32_t>(apHeadPart->cFlags) >> 4) & 1) {
            lighting->SetFlag(BSShaderProperty::BSSP_FLAG_FACE, false);
        }
        break;
    case SkinTintMaterial:
        if (apNPC) {
            NiColorA& tint = static_cast<BSLightingShaderMaterialSkinTint*>(lighting->pMaterial)->kTintColor;
            apNPC->CalculateBodyTintColor(tint, 0, false, false);
        }
        if (texture) {
            BSTSingletonSDMBase_pinstanceS_24->OverrideHeadPartTextures(texture, lighting, BSShaderProperty::TEXTYPE_NORMAL, false);
            BSTSingletonSDMBase_pinstanceS_24->OverrideHeadPartTextures(texture, lighting, BSShaderProperty::TEXTYPE_SMOOTHSPEC, false);
        }
        geometry->UpdateShaderProperty();
        break;
    }
    lighting->PrecacheTextures();
}

}
}   // namespace ns_BSFaceGenUtils_PrepareHeadPartForShaders

// @f4 0x14068c3d0
namespace ns_BSFaceGenUtils_AddBoneTint {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* entry;
};

class NiNode;
class TESRace;

class NiAVObject
{
public:
    struct VTable
    {
        void (*refObjectAndRTTISlots[4])();
        NiNode* (*IsNode)(NiAVObject*);
    };

    const VTable* vtable;
};

class NiNode : public NiAVObject
{};

class TESObjectREFR
{
public:
    struct VTable
    {
        void (*formAndReferenceSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
        void (*referenceSlots[4])();
        TESRace* (*GetRace)(const TESObjectREFR*);
    };

    const VTable* vtable;
};

namespace BGSCharacterMorph
{
struct TransformMinMax;

struct BoneTransformMap
{
    struct Entry
    {
        BSFixedString name;
        TransformMinMax* transform;
        Entry* next;
    };

    unsigned int hashState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    const void* allocatorState;
    Entry* entries;
};

class FacialBoneRegion
{
public:
    unsigned char regionProperties[0x48];
    BoneTransformMap boneTransforms;
};
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

namespace BSFaceGenUtils
{
namespace
{
const unsigned int MaxTintBones = 128;

struct ClearBoneTint
{};

struct FindTintBones
{
    FindTintBones(BSFixedString (&boneNames)[MaxTintBones], unsigned int& boneCount, NiNode*& sceneRoot)
        : names(boneNames), count(boneCount), root(sceneRoot)
    {}

    BSFixedString (&names)[MaxTintBones];
    unsigned int& count;
    NiNode*& root;
};

struct ApplyBoneTint
{
    ApplyBoneTint(unsigned int& boneCount, BSFixedString (&boneNames)[MaxTintBones])
        : count(boneCount), names(boneNames)
    {}

    unsigned int& count;
    BSFixedString (&names)[MaxTintBones];
};
}

void BSVisit_TraverseScenegraphGeometries_lambda_3c0bff4e(NiAVObject* object, const ClearBoneTint& tint);
void BSTScatterTableBase_ForEachImpl_lambda_1ff4ca40(const BGSCharacterMorph::BoneTransformMap& bones, const FindTintBones& tint);
void BSVisit_TraverseScenegraphGeometries_lambda_85f794f5(NiAVObject* object, const ApplyBoneTint& tint);

// src: PC_PDB_2019 0x14068c3d0
void AddBoneTint(TESObjectREFR* reference, int regionID)
{
    NiAVObject* object = reference->vtable->Get3D(reference);
    NiNode* root = object->vtable->IsNode(object);
    BSVisit_TraverseScenegraphGeometries_lambda_3c0bff4e(root, ClearBoneTint());

    if (regionID != INT_MAX)
    {
        unsigned int count = 0;
        BSFixedString names[MaxTintBones];
        const TESRace* race = reference->vtable->GetRace(reference);
        if (race)
        {
            const BGSCharacterMorph::FacialBoneRegion* region = race->GetFacialBoneRegion(static_cast<unsigned int>(regionID));
            if (region)
            {
                BSTScatterTableBase_ForEachImpl_lambda_1ff4ca40(region->boneTransforms, FindTintBones(names, count, root));
                BSVisit_TraverseScenegraphGeometries_lambda_85f794f5(root, ApplyBoneTint(count, names));
            }
        }
    }
}
}
}   // namespace ns_BSFaceGenUtils_AddBoneTint

// @f4 0x14068e000
namespace ns_BSFaceGenUtils_HighlightHair_BSTriShape {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiExtraData : public NiRefObject {
public:
    BSFixedString m_kName;

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* p);
};

class NiIntegersExtraData : public NiExtraData {
public:
    NiIntegersExtraData(unsigned int uiSize, const int* piValue);

    unsigned int m_uiSize;
    int* m_piValue;
};

class NiObjectNET : public NiRefObject {
public:
    bool AddExtraData(const BSFixedString& kKey, NiExtraData* pkExtra);
    bool RemoveExtraData(const BSFixedString& kKey);
};

class BSShaderProperty {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    int iUnknown28;
    int iLastRenderPassState;
    uint64_t uiFlags;
};

class NiSkinInstance {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    unsigned int uiBoneCount;
};

class BSGeometry : public NiObjectNET {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    BSShaderProperty* pShaderProperty;
    NiSkinInstance* pSkinInstance;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
};

class BSTriShape : public BSGeometry {
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

namespace BSFaceGenUtils {
    void HighlightHair(BSTriShape* phair);
}

// Extra data key the highlight indices are stored under.
extern BSFixedString bted_BSFaceGenUtils;

// src: PC_PDB_2019 0x14068e000
void BSFaceGenUtils::HighlightHair(BSTriShape* phair)
{
    if (phair) {
        BSShaderProperty* pProperty = phair->pShaderProperty;
        if (pProperty && (pProperty->uiFlags & 2) > 0) {
            phair->RemoveExtraData(bted_BSFaceGenUtils);
            pProperty->iLastRenderPassState = 0x7FFFFFFF;
            int pindices[128];
            unsigned int uiCount = 0;
            const unsigned int uiBones = phair->pSkinInstance->uiBoneCount;
            for (unsigned int i = 0; i < uiBones; ++i) {
                pindices[uiCount++] = i;
            }
            if (uiCount) {
                NiPointer<NiIntegersExtraData> spData(new NiIntegersExtraData(uiCount, pindices));
                phair->AddExtraData(bted_BSFaceGenUtils, spData);
                pProperty->iLastRenderPassState = 0x7FFFFFFF;
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_HighlightHair_BSTriShape

// @f4 0x14068e210
namespace ns_BSFaceGenUtils_AttachHeadHelper {
class AIProcess;
class Actor;
class BGSHeadPart;
class BSFaceGenNiNode;
class NiAVObject;
class NiNode;
class ScrapHeap;
class TESObjectREFR;

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiTransform {
public:
    NiTransform() : scale(1.0f) {}

    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), updateTask(nullptr), traversalFlags(0), updatePass(0) {}

    float time;
    void* updateTask;
    uint64_t traversalFlags;
    uint32_t updatePass;
};

// Scene-object virtual layout: src: modding community (CommonLibF4).
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;
template <class T> class NiPointer;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    unsigned char metadata[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& update);
    virtual void PerformOp(PerformOpFunc& operation);
    virtual void AttachProperty(NiAlphaProperty* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool needsUpdate);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& update, uint32_t flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* update);
    virtual void UpdateTransformAndBounds(NiUpdateData& update);
    virtual void UpdateTransforms(NiUpdateData& update);
    virtual void PreAttachUpdate(NiNode* parent, NiUpdateData& update);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess& culler);

    NiNode* parent;
    NiTransform local;

private:
    unsigned char worldAndCullData[0xb0];
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(uint32_t index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);
    virtual void DetachChildAt(uint32_t index);
    virtual void DetachChildAt(uint32_t index, NiPointer<NiAVObject>& detached);
    virtual void SetAt(uint32_t index, NiAVObject* child);
    virtual void SetAt(uint32_t index, NiAVObject* child, NiPointer<NiAVObject>& replaced);
    virtual void UpdateUpwardPass(NiUpdateData& update);

private:
    unsigned char childrenAndState[0x20];
};

static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");
static_assert(sizeof(NiNode) == 0x140, "Scene node layout");

class BSFaceGenNiNode : public NiNode {
public:
    enum FaceFlags {
        kUpdateMorphs = 0x04,
        kHeadAttached = 0x10
    };

    virtual void FixSkinInstances(NiNode* root, bool updateBounds);

    float baseRotation[3][4];
    BSFaceGenAnimationData* animationData;
    float lastMorphUpdate;
    uint16_t faceFlags;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase construction, initial reserve and destruction.
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSScrapArray {
public:
    explicit BSScrapArray(uint32_t reserve)
    {
        BSTArrayBase_ctor(&count);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&count, functor, reserve, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
    }

    T* data() const { return static_cast<T*>(allocator.data); }
    uint32_t size() const { return count.size; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase count;
};

class TESObject {};

class TESNPC : public TESObject {
public:
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& parts) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;
    void GetTransform(NiTransform& transform) const;
    void FixDisplayedHeadParts(BSFaceGenNiNode* head, bool removeHidden, bool updateHair);
};

class AIProcess {
public:
    void RefreshClothExtraDataCache(const Actor& actor);
};

class Actor : public TESObjectREFR {
public:
    void StoreHeadNodes(NiAVObject* root, BSFaceGenNiNode* head);

    unsigned char actorData[0x2f8];
    AIProcess* currentProcess;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kHead = 1 };
}

namespace ActorUtils {
NiAVObject* GetBodyPart3D(const TESObject& base, NiAVObject& root, const BGSBodyPartDefs::LIMB_ENUM& limb, bool useFirstPerson);

inline NiNode* GetHeadNode(const TESObject& base, NiAVObject* root)
{
    if (root) {
        const BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::kHead;
        if (NiAVObject* part = GetBodyPart3D(base, *root, limb, false)) {
            return part->IsNode();
        }
    }
    return nullptr;
}
}

struct HeadPartClothVisitor {
    BSFaceGenNiNode*& head;
    const NiTransform& transform;
    NiAVObject*& model;
    TESObjectREFR*& reference;
};

enum HeadPartVisitResult { kStop = 0, kContinue = 1 };
HeadPartVisitResult lambda_70f6e012_operator_call(const HeadPartClothVisitor* visitor, BGSHeadPart* part);

inline void VisitHeadParts(BSScrapArray<BGSHeadPart*>& parts, const HeadPartClothVisitor& visitor)
{
    BGSHeadPart** data = parts.data();
    const uint32_t count = parts.size();
    BGSHeadPart** part = data;
    if (!count) {
        part = nullptr;
    }
    BGSHeadPart** end = nullptr;
    if (count) {
        end = data + count;
    }
    while (part != end && lambda_70f6e012_operator_call(&visitor, *part) == kContinue) {
        ++part;
    }
}

extern const NiPoint3 NiPoint3_ZERO_2;
void ProcessForwardableRequest(void* object, void* updateData);

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068e210
void AttachHeadHelper(const TESNPC* npc, BSFaceGenNiNode* head, TESObjectREFR* reference, Actor* actor)
{
    NiAVObject* model = reference->TESObjectREFR::Get3D();
    NiNode* root;
    NiNode* headBone;
    if (model) {
        root = model->IsNode();
        headBone = ActorUtils::GetHeadNode(*npc, model);
    } else {
        root = nullptr;
        headBone = nullptr;
    }

    NiTransform transform;
    reference->GetTransform(transform);
    const HeadPartClothVisitor prepareCloth = {head, transform, model, reference};
    BSScrapArray<BGSHeadPart*> parts(32);
    npc->GenerateFlattenedHeadPartArray(parts);
    VisitHeadParts(parts, prepareCloth);

    if (headBone && root) {
        head->faceFlags |= BSFaceGenNiNode::kUpdateMorphs;
        head->faceFlags |= BSFaceGenNiNode::kHeadAttached;
        head->local.translation = NiPoint3_ZERO_2;
        root->AttachChild(head, true);
        head->FixSkinInstances(root, true);
        if (BSFaceGenAnimationData* animation = head->animationData) {
            animation->ResetCurrentMorphs(0.0f);
        }
        NiUpdateData update;
        ProcessForwardableRequest(root, &update);
        if (actor) {
            if (AIProcess* process = actor->currentProcess) {
                process->RefreshClothExtraDataCache(*actor);
            }
            actor->StoreHeadNodes(model, head);
        }
    }
    reference->FixDisplayedHeadParts(head, false, true);
}
}
}   // namespace ns_BSFaceGenUtils_AttachHeadHelper

// @f4 0x14068e600
namespace ns_GetFaceGenModel {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSFixedString, 8 bytes)
class BSFixedString
{
public:
    void* pData;
};

// src: PC_PDB_2019 (NiExtraData)
class NiExtraData : public NiRefObject
{
public:
    BSFixedString m_kName;
};

// src: PC_PDB_2019 (NiObjectNET)
class NiObjectNET : public NiRefObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

// src: PC_PDB_2019 (BSTriShape, 368 bytes)
class BSTriShape : public NiObjectNET
{
};

// src: PC_PDB_2019 (BSFaceGenModel)
class BSFaceGenModel : public NiRefObject
{
};

// The face-gen model extra data of a geometry: the model at 0x18.  src: PC_PDB_2019 (BSFaceGenModelExtraData)
class BSFaceGenModelExtraData : public NiExtraData
{
public:
    NiPointer<BSFaceGenModel> spModel;
};

extern const BSFixedString BSFaceGenModelExtraData_sTag;   // the name of the face-gen model extra data

namespace
{
    // The face-gen model attached to the geometry, or null.
    // src: PC_PDB_2019 0x14068e600
    BSFaceGenModel* GetFaceGenModel(BSTriShape* apGeom)
    {
        BSFaceGenModelExtraData* pModelData = apGeom ? static_cast<BSFaceGenModelExtraData*>(apGeom->GetExtraData(BSFaceGenModelExtraData_sTag)) : 0;
        return pModelData ? pModelData->spModel : NiPointer<BSFaceGenModel>();
    }
}
}   // namespace ns_GetFaceGenModel

// @f4 0x14068e6f0
namespace ns_lambda_8fbaf7f8_operator_call {
class BGSHeadPart;
class TESNPC;
class NiCloningProcess;

class NiObject;
struct NiMethods {
  void (*destructor)(NiObject *);
  void (*deleteThis)(NiObject *);
  void (*basePad[8])();
  void *(*isTriShape)(NiObject *);
  void (*nodePad[47])();
  void (*attachChild)(NiObject *, NiObject *, bool);
};

class NiObject {
public:
  NiObject *Clone(NiCloningProcess &process);
  const NiMethods *methods;
  volatile long refCount;
};

template <class T> struct NiPointer {
  T *ptr;
  NiPointer(const NiPointer &other) {
    T *p = other.ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~NiPointer() {
    if (ptr) {
      long count = _InterlockedDecrement(&ptr->refCount);
      if (count == 0)
        ptr->methods->deleteThis(ptr);
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    if (ptr != other.ptr) {
      T *p = other.ptr;
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->methods->deleteThis(old);
    }
    return *this;
  }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->methods->deleteThis(old);
    }
    return *this;
  }
};

struct SkinInstance {
  char skinState[0x48];
  NiObject *rootParent;
};

struct BSTriShape : NiObject {
  char geometryState[0x130];
  SkinInstance *skin;
};

struct NiNode : NiObject {
  char nodeState[0x118];
  NiObject **children;
  unsigned short maxSize, eSize, numObjs;
};

struct ModelEntry {
  char entryState[0x20];
  NiPointer<NiNode> model;
};

struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_BGSDeferredPathHelper(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_BGSDeferredPathHelper(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};

struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_4;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  static void Release(ModelEntry *current) {
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_4;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
  ~ModelHandle() { Release(entry); }
  void Take(ModelHandle &other) {
    ModelEntry *incoming = other.entry;
    ModelEntry *old = entry;
    if (incoming != old) {
      other.entry = 0;
      entry = incoming;
      Release(old);
    }
  }
};

struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(0), priority(3) {
    useLOD = 0;
    forceLoad = 1;
    loadTextures = 0;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};

class BSFaceGenNiNode : public NiNode {
public:
  void SetAnimationData(BSFaceGenAnimationData *data);
  char faceState[0x17c - sizeof(NiNode)];
  unsigned short flags;
  ModelHandle model;
  char tail[0x190 - 0x188];
};

class TESNPC {
public:
  bool QUsingAlternateHeadPartList() const;
  static BGSHeadPart **GetAlternateHeadPartList(const TESNPC *npc);
  static unsigned GetAlternateHeadPartListSize(const TESNPC *npc);

  char npcState[0x70];
  unsigned flags;
  bool IsPreprocessed() const { return (flags >> 20) & 1; }
  char npcState2[0x2d0 - 0x74];
  BGSHeadPart **headParts;
  char npcState3[0x2e8 - 0x2d8];
  unsigned char numHeadParts;
};

extern char BSTScatterTableKernel_deadbeef_38[], BSTScatterTableKernel_deadbeef_39[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
struct CloneMap {
  unsigned pad, size, freeCount, freeIndex;
  void *sentinel;
  void *allocPad;
  void *entries;
  unsigned tail[2];
};

struct CopyMap {
  unsigned pad, size, freeCount, freeIndex;
  void *sentinel;
  void *allocPad;
  void *entries;
  unsigned copyType;
  unsigned char flag;
  float scale[3];
};

class NiCloningProcess {
public:
  void *header;
  CloneMap clones;
  CopyMap copies;
  NiCloningProcess() {
    clones.sentinel = BSTScatterTableKernel_deadbeef_38;
    copies.sentinel = BSTScatterTableKernel_deadbeef_39;
    copies.copyType = NiObjectNET_ms_eCopyType;
    copies.flag = NiObjectNET_ms_cAppendCharacter;
    clones.size = 0;
    clones.freeCount = 0;
    clones.freeIndex = 0;
    clones.entries = 0;
    copies.size = 0;
    copies.freeCount = 0;
    copies.freeIndex = 0;
    copies.entries = 0;
    copies.scale[2] = 1.0f;
    copies.scale[1] = 1.0f;
    copies.scale[0] = 1.0f;
  }
};
extern void BSTScatterTableBase_dtor_BGSGrassManager_2(CopyMap *);
extern void BSTScatterTableBase_dtor_BGSGrassManager(CloneMap *);
// Demand receives the handle and options by address and tests the integer error code.
extern int BSModelDB_Demand_BSModelDB(const char *, ModelHandle &, const ModelArgs &);
extern BSFaceGenNiNode *BSFaceGenNiNode_ctor(void *);
// The name setter receives the face node directly at the base object address.
extern void NiObjectNET_SetName_NiObjectNET(BSFaceGenNiNode *, BSFixedString &&);
extern BSFixedString HeadNodeNameC;
extern BSFaceGenAnimationData *BSFaceGenAnimationData_ctor(void *);
namespace BSFaceGenUtils {
bool PreparePreprocessedHeadPart(const TESNPC *, BSFaceGenNiNode *, const BGSHeadPart *);
}
struct CacheBoneNamesFunctor {};
// Traversal takes the unadjusted scene object and the address of its visitor.
extern int BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor(NiObject *, const CacheBoneNamesFunctor &);
extern bool BSFaceGenManager_bUseRaceMorph_uValue_str, BSFaceGenManager_bUseCustomizationMorphs_uValue_str;

struct PrepareHeadPart {
  TESNPC *npc;
  NiPointer<BSFaceGenNiNode> face;
  void operator()(BGSHeadPart *part) const {
    BSFaceGenUtils::PreparePreprocessedHeadPart(npc, face.ptr, part);
  }
};

struct HeadPartSource {
  NiPointer<BSFaceGenNiNode> &node;
  TESNPC *&actor;
};

class lambda_8fbaf7f885c1949773373430ed7e9b2c {
public:
  const char *path;
  NiPointer<NiNode> &model;
  HeadPartSource source;
  bool &out;
  bool &flag;
  void operator()() const;
};
// src: PC_PDB_2019 0x14068e6f0
void lambda_8fbaf7f885c1949773373430ed7e9b2c::operator()() const {
  ModelHandle hfacegeom;
  ModelArgs args;
  if (!BSModelDB_Demand_BSModelDB(path, hfacegeom, args)) {
    model = hfacegeom.entry->model;
    if (model.ptr->eSize > 0) {
      if (!source.node.ptr) {
        void *memory = MemoryManager::Instance().Allocate(sizeof(BSFaceGenNiNode), 16, true);
        source.node = memory ? BSFaceGenNiNode_ctor(memory) : 0;
        NiObjectNET_SetName_NiObjectNET(source.node.ptr, static_cast<BSFixedString &&>(HeadNodeNameC));
        source.node.ptr->flags |= 0x10;
        source.node.ptr->model.Take(hfacegeom);
      }
      NiNode *root = static_cast<NiNode *>(
          model.ptr->children[model.ptr->numObjs - 1u]);
      for (int i = root->eSize - 1; i >= 0; --i) {
        NiObject *clone = 0;
        NiObject *child = root->children[i];
        if (child) {
          BSTriShape *geometry =
              static_cast<BSTriShape *>(child->methods->isTriShape(child));
          if (geometry && geometry->skin) {
            SkinInstance *skin = geometry->skin;
            NiObject *oldRoot = skin->rootParent;
            skin->rootParent = child;
            NiCloningProcess cloneData;
            clone = child->Clone(cloneData);
            skin->rootParent = oldRoot;
            BSTScatterTableBase_dtor_BGSGrassManager_2(&cloneData.copies);
            BSTScatterTableBase_dtor_BGSGrassManager(&cloneData.clones);
          }
          source.node.ptr->methods->attachChild(source.node.ptr, clone, true);
        }
      }
      if (source.node.ptr && !source.actor->IsPreprocessed()) {
        void *memory = MemoryManager::Instance().Allocate(0x2e8, 0, false);
        BSFaceGenAnimationData *animation =
            memory ? BSFaceGenAnimationData_ctor(memory) : 0;
        source.node.ptr->SetAnimationData(animation);
        source.node.ptr->flags |= 4;
      }
      if (BSFaceGenManager_bUseRaceMorph_uValue_str || BSFaceGenManager_bUseCustomizationMorphs_uValue_str) {
        {
          const HeadPartSource captured = source;
          PrepareHeadPart prepare = {captured.actor, captured.node};
          TESNPC *current = source.actor;
          BGSHeadPart **parts = current->headParts;
          unsigned count = current->numHeadParts;
          if (current->QUsingAlternateHeadPartList()) {
            parts = TESNPC::GetAlternateHeadPartList(current);
            count = TESNPC::GetAlternateHeadPartListSize(current);
          }
          for (unsigned i = 0; i < count; ++i)
            prepare(parts[i]);
        }
        CacheBoneNamesFunctor functor;
        BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor(source.node.ptr, functor);
      }
    }
    out = !flag;
  }
}
}   // namespace ns_lambda_8fbaf7f8_operator_call

// @f4 0x140692d30
namespace ns_FR2MatrixVTC_float_ctor_FR2MatrixVTC_float {
extern __declspec(thread) uint32_t etMemContextS_2;
void std_vector_float_std_allocator_float_resize(uint8_t *, uint64_t);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FR2MatrixVTC_float_ctor_FR2MatrixVTC_float(uint8_t *self,uint8_t *a1)
{

    *(uint64_t *)self = 0;
    *(uint64_t *)(self + 8) = 0;
    *(uint64_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(a1 + 0x1c);
    MemoryContextScope ctx0(0x4d);
    std_vector_float_std_allocator_float_resize((uint8_t *)self, (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)));
    if (((*(int64_t *)(self + 8) - *(int64_t *)self & 0xfffffffffffffffcU) != 0) && ((*(int64_t *)(a1 + 8) - *(int64_t *)a1 & 0xfffffffffffffffcU) != 0)) {
        memcpy((void *)(*(int64_t *)self),(const void *)(*(int64_t *)a1), (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)) << 2);
    }
    return self;
}
}   // namespace ns_FR2MatrixVTC_float_ctor_FR2MatrixVTC_float

// @f4 0x140692df0
namespace ns_FR2MatrixVTC_float_ctor_int_int {
struct GridStorage {
  GridStorage(uint32_t columns, uint32_t rows);
  std::vector<uint32_t> cells;
  uint32_t columns;
  uint32_t rows;
};
extern void std_vector_float_std_allocator_float_resize(GridStorage *grid, uint64_t count);
// src: reasoned construction of a rectangular grid and its cell storage.
GridStorage::GridStorage(uint32_t columnCount, uint32_t rowCount)
    : columns(columnCount), rows(rowCount) {
  std_vector_float_std_allocator_float_resize(this, columnCount * rowCount);
}
}   // namespace ns_FR2MatrixVTC_float_ctor_int_int

// @f4 0x1406933c0
namespace ns_FR2MatrixVTC_float_operator_add {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

inline void FreeMemory(void* apMem)
{
    GetMemoryManager().Deallocate(apMem, false);
}

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
    uint32_t saved;
};

extern void fr2Assert_char_int(const char* apFile, int aiLine);

// std::vector<float> stand-in: _Vector_val holds the pointers.
struct FloatVectorVal : std::_Container_base0 {
    float *_Myfirst, *_Mylast, *_Myend;
};

struct FloatVector : FloatVectorVal {
    FloatVector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~FloatVector() {
        if (_Myfirst != 0) {
            _Orphan_all();
            FreeMemory(_Myfirst);
        }
    }
    void std_vector_float_std_allocator_float_resize(size_t newSize);  // resize
    size_t size() const { return _Mylast - _Myfirst; }
};

template <class T>
class FR2MatrixVTC {
public:
    FR2MatrixVTC(unsigned int r, unsigned int c) : nrows(r), ncols(c) { data.std_vector_float_std_allocator_float_resize(nrows * ncols); }
    FR2MatrixVTC(const FR2MatrixVTC& m) : nrows(m.nrows), ncols(m.ncols)
    {
        ScopedMemoryContext context(0x4d);
        data.std_vector_float_std_allocator_float_resize(ncols * nrows);
        if (data.size() && m.data.size())
            memcpy(data._Myfirst, m.data._Myfirst, sizeof(T) * (ncols * nrows));
    }
    FR2MatrixVTC operator+(const FR2MatrixVTC& m) const;

    FloatVector data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x1406933c0
template <>
FR2MatrixVTC<float> FR2MatrixVTC<float>::operator+(const FR2MatrixVTC<float>& m) const
{
    if (nrows != m.nrows || ncols != m.ncols)
        fr2Assert_char_int("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 0x174);
    FR2MatrixVTC<float> newMat(nrows, ncols);
    float* k = newMat.data._Myfirst;
    const float* j = m.data._Myfirst;
    const float* i = data._Myfirst;
    for (; i != data._Mylast; ++i, ++k, ++j)
        *k = *j + *i;
    return newMat;
}
}   // namespace ns_FR2MatrixVTC_float_operator_add

// @f4 0x1406938a0
namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_operator_call {
class BSRenderData;
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *s);
  ~BSFixedString();
};
class NiRTTI;
class NiTexture {
public:
  char pad[0x38];
  BSRenderData *rendererData;
  static NiTexture *CreateEmpty(const BSFixedString &kFileName, bool abIsSRGB, bool formal);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *t);
};
typedef NiPointer<NiTexture> NiTexturePtr;
class TextureSet {
public:
  virtual void Pad0();
  virtual void Pad1();
  virtual void Pad2();
  virtual void Pad3();
  virtual void Pad4();
  virtual void Pad5();
  virtual void Pad6();
  virtual void Pad7();
  virtual void Pad8();
  virtual void Pad9();
  virtual void Pad10();
  virtual void Pad11();
  virtual void Pad12();
  virtual void Pad13();
  virtual void Pad14();
  virtual void Pad15();
  virtual void Pad16();
  virtual void Pad17();
  virtual void Pad18();
  virtual void Pad19();
  virtual void Pad20();
  virtual void Pad21();
  virtual void Pad22();
  virtual void Pad23();
  virtual void Pad24();
  virtual void Pad25();
  virtual void Pad26();
  virtual void Pad27();
  virtual void Pad28();
  virtual void Pad29();
  virtual void Pad30();
  virtual void Pad31();
  virtual void Pad32();
  virtual void Pad33();
  virtual void Pad34();
  virtual void Pad35();
  virtual void Pad36();
  virtual void Pad37();
  virtual void Pad38();
  virtual void Pad39();
  virtual void Pad40();
  virtual void Pad41();
  virtual void Pad42();
  virtual void Pad43();
  virtual void SetTextureFilename(unsigned index, const char *name);
};
class BSShaderMaterial {
public:
  virtual void Pad0();
  virtual void Pad1();
  virtual void Pad2();
  virtual void Pad3();
  virtual void Pad4();
  virtual int GetType();
  char pad[0x40];
  NiTexturePtr diffuse;
  NiTexturePtr normal;
  char pad2[8];
  NiTexturePtr smoothSpec;
  char pad3[0x10];
  TextureSet *textureSet;
};
class BSShaderProperty {
public:
  void ClearRenderPasses();
  virtual void Pad0();
  virtual void Pad1();
  virtual const NiRTTI *GetRTTI();
  char pad[0x50];
  BSShaderMaterial *material;
};
class BSGeometry {
public:
  char pad[0x138];
  BSShaderProperty *shaderProperty;
};
class TESFile {
public:
  bool GetSmallFile() const;
  char pad[0x70];
  char fileName[260];
};
class TESForm {
public:
  char pad[0x14];
  unsigned formID;
  TESFile *GetFile(int aiIndex) const;
};
class TESNPC : public TESForm {};
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
class BSRenderTargetManager;
extern BSRenderTargetManager BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(BSRenderTargetManager *self, int aTarget);
extern BSRenderData *BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(BSRenderTargetManager *self, int aTarget, bool aForceSRGB, bool aMipMaps, int aeUsage);
extern void BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(BSRenderTargetManager *self, int aTarget, BSRenderData *apTexture, bool aMipMaps, bool acceptSrgbConversion);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSRenderTargetManager *self, int aRenderTarget);
int FormatTextBuffer(char *buffer, size_t size, const char *format, ...);
extern const char string_463[], string_464[], string_465[];


namespace BSFaceGenUtils {
struct UpdateFaceCustomizationTexturesFunctor {
  TESNPC *pNPC;
  const bool bForceNewTextures;
  const bool bUpdateTextureFilenamesOnly;
  int operator()(BSGeometry *apGeometry);
};
// src: PC_PDB_2019 0x1406938a0
int UpdateFaceCustomizationTexturesFunctor::operator()(BSGeometry *apGeometry) {
  int result = 0;
  BSShaderProperty *prop = apGeometry->shaderProperty;
  if (prop && prop->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
    BSShaderMaterial *mat = prop->material;
    if (mat && mat->GetType() == 4) {
      if (!bUpdateTextureFilenamesOnly) {
        prop->ClearRenderPasses();
        BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(&BSGraphics_gRenderTargetManager, 0x10);
        BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(&BSGraphics_gRenderTargetManager, 0x11);
        BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(&BSGraphics_gRenderTargetManager, 0x12);
        if (bForceNewTextures) {
          mat->diffuse = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationDiffuse"), true, false);
          mat->diffuse.ptr->rendererData = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x10, true, true, 0);
          mat->normal = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationNormals"), false, false);
          mat->normal.ptr->rendererData = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x11, false, true, 0);
          mat->smoothSpec = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationSmoothSpec"), false, false);
          mat->smoothSpec.ptr->rendererData = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x12, false, true, 0);
        } else {
          if (mat->diffuse.ptr)
            BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x10, mat->diffuse.ptr->rendererData, true, true);
          if (mat->normal.ptr)
            BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x11, mat->normal.ptr->rendererData, true, false);
          if (mat->smoothSpec.ptr)
            BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x12, mat->smoothSpec.ptr->rendererData, true, false);
        }
      }
      TESFile *file = pNPC->GetFile(0);
      if (file) {
        char filenameDDS[260];
        unsigned mask = file->GetSmallFile() ? 0xfff : 0xffffff;
        FormatTextBuffer(filenameDDS, 260, string_463, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(0, filenameDDS);
        FormatTextBuffer(filenameDDS, 260, string_464, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(1, filenameDDS);
        FormatTextBuffer(filenameDDS, 260, string_465, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(7, filenameDDS);
      }
      BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 0x10);
      BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 0x11);
      BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 0x12);
      result = 1;
    }
  }
  return result;
}
}
}   // namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_operator_call
