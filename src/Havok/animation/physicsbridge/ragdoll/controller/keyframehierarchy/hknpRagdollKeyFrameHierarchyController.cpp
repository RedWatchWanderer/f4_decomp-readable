// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a767a0
namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdollKeyFrameHierarchyController_2 {
struct hknpRagdollKeyFrameArray
{
    void* data;
    int size;
    int capacityAndFlags;
    void Init() { data = 0; size = 0; capacityAndFlags = 0x80000000; }
};

struct hknpRagdollKeyFrameHierarchyController
{
    const void* vtable;
    char base08[0x38];
    hknpRagdollKeyFrameArray bones;
    char pad50[0x18];
    void* rootTarget;
    void* rootSource;
    char pad78[0x48];
    hknpRagdollKeyFrameArray targets;
    hknpRagdollKeyFrameArray outputs;
};

extern const void* const hknpRagdollKeyFrameHierarchyController_vftable;
void hknpRagdollController_ctor(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, bool flag);
void hknpRagdollKeyFrameHierarchyController_init(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, void* skeleton, bool flag);
void hknpRagdollKeyFrameHierarchyController_updateControlData_hknpRagdollKeyFrameHierarchyController(hknpRagdollKeyFrameHierarchyController* controller, void* params, void* world);

// src: RTTI hknpRagdollKeyFrameHierarchyController (constructor)
hknpRagdollKeyFrameHierarchyController* ConstructRagdollKeyFrameHierarchyController(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, void* skeleton, void* params, void* world)
{
    hknpRagdollController_ctor(controller, ragdoll, true);
    controller->vtable = &hknpRagdollKeyFrameHierarchyController_vftable;
    controller->bones.Init();
    controller->rootTarget = 0;
    controller->rootSource = 0;
    controller->targets.Init();
    controller->outputs.Init();
    hknpRagdollKeyFrameHierarchyController_init(controller, ragdoll, skeleton, true);
    hknpRagdollKeyFrameHierarchyController_updateControlData_hknpRagdollKeyFrameHierarchyController(controller, params, world);
    return controller;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdollKeyFrameHierarchyController_2

// @f4 0x141a76860
namespace ns_hknpRagdollKeyFrameHierarchyController_getOutput {
struct Inner {
    uint8_t unk00[0x20];
    int32_t* firstValues;
    int32_t firstCount;
    uint8_t unk2c[0x1c];
    int32_t* secondValues;
    int32_t secondCount;
};

struct Container {
    uint8_t unk00[0x10];
    Inner* inner;
    uint8_t unk18[0xb8];
    int32_t* results;
};

static inline int32_t findIndex(Inner* inner, int32_t* Inner::*valuesField, int64_t count, int32_t target)
{
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        const int32_t* values = inner->*valuesField;
        do
        {
            if (*values == target)
                return index;
            ++i;
            ++index;
            ++values;
        } while (i < count);
    }
    return -1;
}

int32_t* hknpRagdollKeyFrameHierarchyController_getOutput(Container* container, int32_t value)
{
    Inner* inner = container->inner;
    int32_t result = 0;
    int32_t first = findIndex(inner, &Inner::firstValues, inner->firstCount, value);
    if (first == -1)
        result = -1;
    else
        result = findIndex(inner, &Inner::secondValues, inner->secondCount, first);
    return &container->results[result];
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_getOutput

// @f4 0x141a768f0
namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData_hknpRagdollKeyFrameHierarchyUtility_ControlData {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpRagdoll;
class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility {
struct ControlData {
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

struct RagdollControl {
    hknpRagdoll* m_ragdoll;
    hknpWorld* m_world;
    float m_deltaTime;
    const int* m_controlDataIndices;
    const float* m_boneWeights;
};
}

class hknpRagdollController : public hkReferencedObject {
protected:
    hkRefPtr<hknpRagdoll> m_ragdoll;
    float m_weight;
    hkArray<hkQsTransformf> m_desiredPoseLocalSpace;
    hkArray<float> m_boneWeights;
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController {
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> m_controlDatas;
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;

public:
    void updateControlData(const hknpRagdollKeyFrameHierarchyUtility::ControlData& data);
};

// src: PC_PDB_2019 0x141a768f0
void hknpRagdollKeyFrameHierarchyController::updateControlData(
    const hknpRagdollKeyFrameHierarchyUtility::ControlData& data)
{
    m_controlDatas.clear();
    m_controlDatas._pushBack(hkContainerHeapAllocator_s_alloc, data);
    m_ragdollControl.m_controlDataIndices = nullptr;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData_hknpRagdollKeyFrameHierarchyUtility_ControlData

// @f4 0x141a769b0
namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData_hknpRagdollKeyFrameHierarchyController {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpRagdoll;
class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
struct ControlData
{
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

struct RagdollControl
{
    hknpRagdoll* m_ragdoll;
    hknpWorld* m_world;
    float m_deltaTime;
    const int* m_controlDataIndices;
    const float* m_boneWeights;
};
}

class hknpRagdollController : public hkReferencedObject
{
protected:
    hkRefPtr<hknpRagdoll> m_ragdoll;
    float m_weight;
    hkArray<hkQsTransformf> m_desiredPoseLocalSpace;
    hkArray<float> m_boneWeights;
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void updateControlData(const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData>& controlData,
                           const int* controlDataIndices);

private:
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> m_controlData;
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;
};

// src: PC_PDB_2019 0x141a769b0
void hknpRagdollKeyFrameHierarchyController::updateControlData(
    const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData>& controlData,
    const int* controlDataIndices)
{
    m_controlData.clear();
    m_controlData._append(hkContainerHeapAllocator_s_alloc, controlData.begin(), controlData.getSize());
    m_ragdollControl.m_controlDataIndices = controlDataIndices;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_updateControlData_hknpRagdollKeyFrameHierarchyController

// @f4 0x141a76a20
namespace ns_hknpRagdollKeyFrameHierarchyController_reinitialize {
struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    bool operator!=(const hknpBodyId& o) const { return m_value != o.m_value; }
    static hknpBodyId invalid() { hknpBodyId b; b.m_value = INVALID; return b; }
    uint32_t m_value;
};

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
struct WorkElem { char pad[0x40]; };
void initialize(const hknpWorld* world, hknpBodyId bodyId, WorkElem& elem);
}

struct hknpRagdoll
{
    char pad00[0x20];
    hknpBodyId* m_bodyIds;      // 0x20
    char pad28[0x48 - 0x28];
    int* m_boneToBodyMap;       // 0x48
};

class hknpRagdollController
{
public:
    virtual ~hknpRagdollController();
    char pad08[0x38];
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void reinitialize(int boneIndex);

    char pad40[0x10];
    const hknpRagdoll* m_ragdoll;           // 0x50
    hknpWorld* m_world;                     // 0x58
    char pad60[0xc0 - 0x60];
    hknpRagdollKeyFrameHierarchyUtility::WorkElem* m_buffer;    // 0xc0
};

// src: PC_PDB_2019 0x141a76a20
void hknpRagdollKeyFrameHierarchyController::reinitialize(int boneIndex)
{
    int bodyIndex = m_ragdoll->m_boneToBodyMap[boneIndex];
    hknpBodyId bodyId = (bodyIndex != -1) ? m_ragdoll->m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    if (bodyId.isValid())
        hknpRagdollKeyFrameHierarchyUtility::initialize(m_world, bodyId, m_buffer[boneIndex]);
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_reinitialize

// @f4 0x141a76ad0
namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool {
// src: reasoned - hknpRagdollKeyFrameHierarchyController constructor.

extern "C" char hknpRagdollKeyFrameHierarchyController_vftable[];

struct Self
{
    void* m_vtbl;
    char m_pad0[0x40 - 8];
    void* m_p40;
    int m_i48;
    volatile int m_i4c;
    char m_pad1[0x68 - 0x50];
    void* m_p68;
    void* m_p70;
    char m_pad2[0xc0 - 0x78];
    void* m_pc0;
    int m_ic8;
    volatile int m_icc;
    void* m_pd0;
    int m_id8;
    volatile int m_idc;
};

void hknpRagdollController_ctor(void* self, void* arg, bool flag);
void hknpRagdollKeyFrameHierarchyController_init(void* self, void* a, void* b, bool flag);

Self* hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool(Self* self, void* arg2, void* arg3, bool flag)
{
    hknpRagdollController_ctor(self, arg2, flag);

    self->m_vtbl = hknpRagdollKeyFrameHierarchyController_vftable;
    self->m_i4c = 0x80000000;
    self->m_p40 = 0;
    self->m_i48 = 0;
    self->m_p68 = 0;
    self->m_p70 = 0;
    self->m_pc0 = 0;
    self->m_ic8 = 0;
    self->m_icc = 0x80000000;
    self->m_idc = 0x80000000;
    self->m_pd0 = 0;
    self->m_id8 = 0;

    hknpRagdollKeyFrameHierarchyController_init(self, arg2, arg3, flag);
    return self;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_ctor_hknpRagdoll_hknpWorld_bool

// @f4 0x141a76b90
namespace ns_hknpRagdollKeyFrameHierarchyController_init {
class hkMemoryAllocator;

// Shared heap allocator used by the container classes.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArray
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* begin() { return m_data; }
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    // src: reasoned name
    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
    }

    // src: reasoned name
    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

// src: reasoned name
struct hkaBone
{
    uint64_t unk00; // src: reasoned name
    uint64_t unk08; // src: reasoned name
};

// src: reasoned name
class hkaSkeleton
{
public:
    uint64_t unk00;              // src: reasoned name
    uint64_t unk08;              // src: reasoned name
    uint64_t unk10;              // src: reasoned name
    uint64_t unk18;              // src: reasoned name
    uint64_t unk20;              // src: reasoned name
    hkArray<hkaBone> m_bones;    // src: reasoned name
};

class hknpRagdoll
{
public:
    uint64_t unk00;          // src: reasoned name
    uint64_t unk08;          // src: reasoned name
    uint64_t unk10;          // src: reasoned name
    uint64_t unk18;          // src: reasoned name
    uint64_t unk20;          // src: reasoned name
    uint64_t unk28;          // src: reasoned name
    uint64_t unk30;          // src: reasoned name
    uint64_t unk38;          // src: reasoned name
    hkaSkeleton* m_skeleton; // src: reasoned name
};

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
    struct WorkElem
    {
        uint64_t unk00; // src: reasoned name
        uint64_t unk08; // src: reasoned name
        uint64_t unk10; // src: reasoned name
        uint64_t unk18; // src: reasoned name
        uint64_t unk20; // src: reasoned name
        uint64_t unk28; // src: reasoned name
        uint64_t unk30; // src: reasoned name
        uint64_t unk38; // src: reasoned name
    };

    struct RagdollControl
    {
        hknpRagdoll* m_ragdoll; // src: reasoned name
        hknpWorld* m_world;     // src: reasoned name
        uint64_t unk10;         // src: reasoned name
        uint64_t unk18;         // src: reasoned name
        uint64_t unk20;         // src: reasoned name
        uint64_t unk28;         // src: reasoned name
        uint64_t unk30;         // src: reasoned name
        uint64_t unk38;         // src: reasoned name
        uint64_t unk40;         // src: reasoned name
        uint64_t unk48;         // src: reasoned name
        uint64_t unk50;         // src: reasoned name
        uint64_t unk58;         // src: reasoned name
        uint64_t unk60;         // src: reasoned name
        WorkElem* m_workElems;  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141a75490
    void initialize(const RagdollControl& control, WorkElem* workElems);
}

class hknpRagdollKeyFrameHierarchyController
{
public:
    virtual ~hknpRagdollKeyFrameHierarchyController();

private:
    void init(hknpRagdoll* ragdoll, hknpWorld* world, bool initializeWorkElems);

public:
    uint64_t unk08;                                                  // src: reasoned name
    hknpRagdoll* m_ragdoll;                                          // src: reasoned name
    uint64_t unk18;                                                  // src: reasoned name
    uint64_t unk20;                                                  // src: reasoned name
    uint64_t unk28;                                                  // src: reasoned name
    uint64_t unk30;                                                  // src: reasoned name
    uint64_t unk38;                                                  // src: reasoned name
    uint64_t unk40;                                                  // src: reasoned name
    uint64_t unk48;                                                  // src: reasoned name
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_control;   // src: reasoned name
    hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem> m_workElems; // src: reasoned name
    hkArray<int> m_boneStates;                                       // src: reasoned name
};

// src: PC_PDB_2019 0x141a76b90
void hknpRagdollKeyFrameHierarchyController::init(hknpRagdoll* ragdoll, hknpWorld* world, bool initializeWorkElems)
{
    m_control.m_ragdoll = ragdoll;
    m_control.m_world = world;
    if (initializeWorkElems)
    {
        m_workElems.setSize(m_ragdoll->m_skeleton->m_bones.getSize());
        m_control.m_workElems = m_workElems.begin();
        hknpRagdollKeyFrameHierarchyUtility::initialize(m_control, m_workElems.begin());

        m_boneStates.setSize(m_ragdoll->m_skeleton->m_bones.getSize());
        for (int i = 0; i < m_boneStates.getSize(); i++)
        {
            m_boneStates[i] = 0;
        }
    }
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_init

// @f4 0x141a76ee0
namespace ns_hknpRagdollKeyFrameHierarchyController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpRagdollKeyFrameHierarchyController_dtor(void* self);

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
    hknpRagdollKeyFrameHierarchyController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpRagdollKeyFrameHierarchyController_scalar_deleting_dtor
