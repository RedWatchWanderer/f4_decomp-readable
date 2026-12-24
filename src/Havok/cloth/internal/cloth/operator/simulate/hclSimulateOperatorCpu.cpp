// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141ebd500
namespace ns_hclSimulateOperator_spuElfsSupported {
class hclSimulateOperator;

unsigned int hclSimulateOperator_spuElfsSupported(const hclSimulateOperator*)
{
    return 1u;
}
}   // namespace ns_hclSimulateOperator_spuElfsSupported

// @f4 0x141ebd510
namespace ns_hclSimulateOperator_spuSupported {
extern "C" uint8_t HK_flyingcolors_cloth_hclSimulateOperatorCpu;

extern "C" void hclProcessFlyingColors_hclSimulateOperatorCpu(uint8_t* flag);

struct Item;

struct BoolResult {
    ~BoolResult() {}
    uint8_t value;
};

struct Info {
    uint8_t unk00[0x10];
    int32_t type;
    uint8_t unk14[4];
    uint16_t size;
};

struct Inner {
    uint8_t unk00[0x88];
    Info* info;
};

static inline bool isOverLimit(const Info* info)
{
    return info->type == 5 && info->size > 0x20;
}

struct Element {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual BoolResult unk28(const Item* item);
};

struct Provider {
    uint8_t unk00[0xb8];
    Element** elements;
    int32_t elementCount;
};

struct Item {
    uint8_t unk00[0x10];
    Provider* provider;
    uint8_t unk18[8];
    int32_t maxValue;
    uint8_t unk24[0xac];
    Inner** groupA;
    int32_t groupACount;
    Inner** groupB;
    int32_t groupBCount;
};

struct ClothInstance {
    uint8_t unk00[0x20];
    Item** items;
};

struct Operator {
    BoolResult hclSimulateOperator_spuSupported(const ClothInstance* cloth) const;

    uint8_t unk00[0x20];
    int32_t clothIndex;
    uint8_t unk24[0xc];
    const int32_t* indices;
    int32_t indexCount;
};

BoolResult Operator::hclSimulateOperator_spuSupported(const ClothInstance* cloth) const
{
    BoolResult result;

    if (HK_flyingcolors_cloth_hclSimulateOperatorCpu == 0)
    {
        hclProcessFlyingColors_hclSimulateOperatorCpu(&HK_flyingcolors_cloth_hclSimulateOperatorCpu);
        if (HK_flyingcolors_cloth_hclSimulateOperatorCpu == 0)
        {
            result.value = 0;
            return result;
        }
    }

    Item* item = cloth->items[clothIndex];
    if (item->maxValue > 0x400)
    {
        result.value = 0;
        return result;
    }

    for (int32_t i = 0; i < item->groupACount; ++i)
    {
        if (isOverLimit(item->groupA[i]->info))
        {
            result.value = 0;
            return result;
        }
    }

    for (int32_t i = 0; i < item->groupBCount; ++i)
    {
        if (isOverLimit(item->groupB[i]->info))
        {
            result.value = 0;
            return result;
        }
    }

    if (indexCount > 0)
    {
        for (int32_t i = 0; i < indexCount; ++i)
        {
            int32_t index = indices[i];
            if (index < 0)
                continue;
            Element* element = item->provider->elements[index];
            if (element->unk28(item).value == 0)
            {
                result.value = 0;
                return result;
            }
        }
    }
    else
    {
        for (int32_t i = 0; i < item->provider->elementCount; ++i)
        {
            Element* element = item->provider->elements[i];
            if (element->unk28(item).value == 0)
            {
                result.value = 0;
                return result;
            }
        }
    }

    result.value = 1;
    return result;
}
}   // namespace ns_hclSimulateOperator_spuSupported

// @f4 0x141ebd6c0
namespace ns_hclSimulateOperator_getBufferUsage {
class hclBufferUsageTracker;

class hclSimClothOperator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void updateBufferUsage(hclBufferUsageTracker& a_tracker);  // 38
};

template <class T>
struct hkArray
{
	T*      m_data;      // 00
	int32_t m_size;      // 08
	int32_t m_capacity;  // 0C
};

class hclSimClothData  // src: RTTI
{
public:
	uint8_t                       unk00[0xB8];
	hkArray<hclSimClothOperator*> m_operators;  // B8
};

class hclClothData  // src: RTTI
{
public:
	uint8_t                   unk00[0x18];
	hkArray<hclSimClothData*> m_simClothDatas;  // 18
};

class hclBufferUsageTracker  // src: RTTI
{
public:
	const hclClothData* getClothData() const;
};

class hclOperatorSubset
{
public:
	void hclSimulateOperator_getBufferUsage(hclBufferUsageTracker& a_tracker);

	uint8_t          unk00[0x20];
	int32_t          m_simClothIndex;     // 20
	uint8_t          unk24[0xC];
	hkArray<int32_t> m_operatorIndices;   // 30
};

void hclOperatorSubset::hclSimulateOperator_getBufferUsage(hclBufferUsageTracker& a_tracker)
{
	int32_t simIndex = m_simClothIndex;
	const hclSimClothData* simCloth = a_tracker.getClothData()->m_simClothDatas.m_data[simIndex];
	if (m_operatorIndices.m_size > 0) {
		for (int32_t i = 0; i < m_operatorIndices.m_size; ++i) {
			int32_t index = m_operatorIndices.m_data[i];
			if (index >= 0)
				simCloth->m_operators.m_data[index]->updateBufferUsage(a_tracker);
		}
	} else {
		for (int32_t i = 0; i < simCloth->m_operators.m_size; ++i)
			simCloth->m_operators.m_data[i]->updateBufferUsage(a_tracker);
	}
}
}   // namespace ns_hclSimulateOperator_getBufferUsage

// @f4 0x141ebd790
namespace ns_hclSimulateOperator_getTransformSetUsage {
class Element
{
public:
    virtual ~Element();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Apply(void* target);
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint16_t unk2C;
    bool hasExtra;
    uint8_t unk2F;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int32_t extraKey;
    uint32_t unk84;
    int32_t* extraValues;
    int32_t extraCount;
    uint32_t unk94;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    Element** elements;
    int32_t elementCount;
    uint32_t unkC4;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    int32_t finalKey;
    int32_t finalValue;
};

struct EntryTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry** entries;
};

struct Selector
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t entryIndex;
    uint32_t unk24;
    uint64_t unk28;
    int32_t* indices;
    int32_t indexCount;
};

EntryTable* hclTransformSetUsageTracker_getClothData(void* target);
void hclTransformSetUsageTracker_flagTransformRead(void* target, int32_t key, int32_t value, int32_t flags);

void hclSimulateOperator_getTransformSetUsage(Selector* self, void* target)
{
    int32_t entryIndex = self->entryIndex;
    Entry* entry = hclTransformSetUsageTracker_getClothData(target)->entries[entryIndex];
    int32_t i;
    if (self->indexCount > 0)
    {
        for (i = 0; i < self->indexCount; ++i)
        {
            int32_t index = self->indices[i];
            if (index >= 0)
                entry->elements[index]->Apply(target);
        }
    }
    else
    {
        for (i = 0; i < entry->elementCount; ++i)
            entry->elements[i]->Apply(target);
    }

    if (entry->extraKey > -1)
    {
        for (i = 0; i < entry->extraCount; ++i)
            hclTransformSetUsageTracker_flagTransformRead(target, entry->extraKey, entry->extraValues[i], 0);
    }

    if (entry->hasExtra)
        hclTransformSetUsageTracker_flagTransformRead(target, entry->finalKey, entry->finalValue, 0);
}
}   // namespace ns_hclSimulateOperator_getTransformSetUsage

// @f4 0x141ebd8d0
namespace ns_hclSimulateOperator_getStepTempMemorySize {
class hclSimulateOperator;

int hclSimulateOperator_getStepTempMemorySize(const hclSimulateOperator*)
{
    return 0;
}
}   // namespace ns_hclSimulateOperator_getStepTempMemorySize

// @f4 0x141ebd8e0
namespace ns_hclSimulateOperator_prepareStepTempMemory {
class hclSimulateOperator;

int hclSimulateOperator_prepareStepTempMemory(const hclSimulateOperator*)
{
    return 0;
}
}   // namespace ns_hclSimulateOperator_prepareStepTempMemory

// @f4 0x141ebd8f0
namespace ns_hclSimulateOperator_getOperatorTempMemorySize {
struct Inner {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Node {
    uint8_t unk00[0x10];
    Inner* unk10;
};

struct Container {
    uint8_t unk00[0x20];
    Node** items;
};

struct Owner {
    uint8_t unk00[0x20];
    int index;
};

struct Info {
    uint8_t unk00[0x1c];
    uint8_t flag;
};

struct Dims {
    uint8_t unk00[0x128];
    uint16_t a;
    uint16_t b;
};

Info* hclSimClothInstance_getSimulationInfo(Node* node);
bool hclSimClothInstance_isPinchDetectionRequired(Node* node);

uint32_t hclSimulateOperator_getOperatorTempMemorySize(Owner* owner, Container* container)
{
    Node* node = container->items[owner->index];
    Dims* dims = (Dims*)node->unk10;

    if (hclSimClothInstance_getSimulationInfo(node)->flag != 0 && hclSimClothInstance_isPinchDetectionRequired(node))
    {
        uint32_t count = (uint32_t)(uint16_t)(dims->b - dims->a) + 1;
        uint32_t a = (count * 3) << 4;
        uint32_t b = (count + 0xf) & 0xfffffff0;
        a = (a + 0x7f) & 0xffffff80;
        b = b * 3;
        return a + b;
    }
    return 0;
}
}   // namespace ns_hclSimulateOperator_getOperatorTempMemorySize

// @f4 0x141ebd970
namespace ns_hclSimulateOperator_prepareOperatorTempMemory {
class hclClothData;

struct hclSimClothData
{
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        hkReal m_globalDampingPerSecond;
        hkReal m_collisionTolerance;
        hkUint32 m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    hkUint8 unk00[0x128];
    hkUint16 m_minPinchedParticleIndex;
    hkUint16 m_maxPinchedParticleIndex;
};

class hclSimClothInstance
{
public:
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    bool isPinchDetectionRequired() const;

    hkUint8 unk00[0x10];
    const hclSimClothData* m_simClothData;
    hkUint8 unk18[0x170];
    hkVector4f* m_contactPoints;
    hkUint16* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    hkInt8* m_contactPinchPriority;
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
};

class hclSimulateOperator : public hkReferencedObject
{
public:
    virtual unsigned int _prepareOperatorTempMemory(const hclClothInstance* clothInstance, void* operatorBuffer) const;

    hkStringPtr m_name;
    hkUint32 m_operatorID;
    hkUint32 unk1C;
    hkUint32 m_simClothIndex;
    hkUint32 m_subSteps;
    int m_numberOfSolveIterations;
    hkArray<int, hkContainerHeapAllocator> m_constraintExecution;
    hkBool m_adaptConstraintStiffness;
};

// src: PC_PDB_2019 0x141ebd970
unsigned int hclSimulateOperator::_prepareOperatorTempMemory(const hclClothInstance* clothInstance, void* operatorBuffer) const
{
    hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[m_simClothIndex];
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    if (!simClothInstance->getSimulationInfo().m_pinchDetectionEnabled || !simClothInstance->isPinchDetectionRequired())
    {
        return 0;
    }

    const hkPadSpu<hkUint32> numParticles(
        static_cast<hkUint16>(simClothData->m_maxPinchedParticleIndex - simClothData->m_minPinchedParticleIndex) + 1);
    simClothInstance->m_contactPoints = static_cast<hkVector4f*>(operatorBuffer);

    const hkUint32 contactPointsSize = HK_NEXT_MULTIPLE_OF(128, numParticles * 3 * sizeof(hkVector4f));
    const hkUint32 contactEnabledSize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkBool));
    const hkUint32 particlePinchedSize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkBool));
    const hkUint32 contactPinchPrioritySize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkInt8));

    operatorBuffer = hkAddByteOffset(operatorBuffer, contactPointsSize);
    simClothInstance->m_contactEnabled = static_cast<hkBool*>(operatorBuffer);
    operatorBuffer = hkAddByteOffset(operatorBuffer, contactEnabledSize);
    simClothInstance->m_particlePinched = static_cast<hkBool*>(operatorBuffer);
    simClothInstance->m_contactPinchPriority = static_cast<hkInt8*>(hkAddByteOffset(operatorBuffer, particlePinchedSize));

    return contactPointsSize + contactEnabledSize + particlePinchedSize + contactPinchPrioritySize;
}
}   // namespace ns_hclSimulateOperator_prepareOperatorTempMemory

// @f4 0x141ebf660
namespace ns_hclSimulateOperator_releaseStuckParticlesCpu {
struct hkSimdFloat32
{
    __m128 m_quad;
};

struct hclConstraintSet
{
    uint64_t m_vtable;
    uint64_t m_memSizeAndFlags;
    const char* m_name;
    int m_type;
};

struct hclSimClothData
{
    uint64_t m_unk00[23];
    hclConstraintSet** m_constraintSets;
    int m_numConstraintSets;
    uint32_t m_unkC4[29];
    bool m_releaseStuckParticles;
    float m_stretchFactor;
};

class hclSimClothInstance
{
public:
    uint64_t m_vtable;
    uint64_t m_memSizeAndFlags;
    const hclSimClothData* m_simClothData;
};

struct hclStandardLinkConstraintSet;
struct hclStandardLinkConstraintSetMx;
class hkVector4f;

extern void hclLandscapeUtil_releaseStuckParticles_hclLandscapeUtil(const hclSimClothInstance* simClothInstance, const hclStandardLinkConstraintSet* constraintSet, const hkSimdFloat32& stretchFactorSquared, hkVector4f* contactPlanes);
extern void hclLandscapeUtil_releaseStuckParticles_hclLandscapeUtil_2(const hclSimClothInstance* simClothInstance, const hclStandardLinkConstraintSetMx* constraintSet, const hkSimdFloat32& stretchFactorSquared, hkVector4f* contactPlanes);

class hclSimulateOperator
{
public:
    void _releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const;
};

// src: PC_PDB_2019 0x141ebf660
void hclSimulateOperator::_releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const
{
    if (simClothInstance->m_simClothData->m_releaseStuckParticles)
    {
        hkSimdFloat32 stretchFactorSquared;
        stretchFactorSquared.m_quad = _mm_set1_ps(simClothInstance->m_simClothData->m_stretchFactor);

        for (int i = 0; i < simClothInstance->m_simClothData->m_numConstraintSets; ++i)
        {
            const hclConstraintSet* constraintSet = simClothInstance->m_simClothData->m_constraintSets[i];
            switch (constraintSet->m_type)
            {
            case 1:
                hclLandscapeUtil_releaseStuckParticles_hclLandscapeUtil(simClothInstance, (const hclStandardLinkConstraintSet*)constraintSet, stretchFactorSquared, contactPlanes);
                break;
            case 13:
                hclLandscapeUtil_releaseStuckParticles_hclLandscapeUtil_2(simClothInstance, (const hclStandardLinkConstraintSetMx*)constraintSet, stretchFactorSquared, contactPlanes);
                break;
            }
        }
    }
}
}   // namespace ns_hclSimulateOperator_releaseStuckParticlesCpu

// @f4 0x141ebf770
namespace ns_hclNormalsFlipper_flip_8_normals_hclSimulateOperatorCpu {
extern __declspec(align(16)) const hkInt32 xmm_40800000408000004080000040800000[4];

class hclNormalsFlipper {
public:
    static void flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)xmm_40800000408000004080000040800000;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}
}   // namespace ns_hclNormalsFlipper_flip_8_normals_hclSimulateOperatorCpu

// @f4 0x141ebfb20
namespace ns_mergeActiveActions {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hclAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const bool* isActive(char* out);
};

template <typename T>
struct hkArray
{
    static void constructWithCopy(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; i++)
            dst[i] = src[i];
    }
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        constructWithCopy(m_data + m_size, 1, &t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ebfb20
void _mergeActiveActions(hkArray<hclAction*>& actionsSource, hkArray<hclAction*>& actionsMerged)
{
    for (int i = 0; i < actionsSource.m_size; i++)
    {
        char tmp[8];
        if (*actionsSource.m_data[i]->isActive(tmp))
            actionsMerged.pushBack(actionsSource.m_data[i]);
    }
}
}   // namespace ns_mergeActiveActions

// @f4 0x141ebfbd0
namespace ns_hclProcessFlyingColors {
// src: PC_PDB_2019 0x141ebfbd0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char HK_CLOTH_KEYCODE[]; // the embedded keycode string
extern const char string_2319[]; // the invalid-key message string
extern const char string_2320[]; // the expired-key message string

// ours: reads one hexadecimal digit (inlined by the compiler at its call sites, as in the game)
static inline int hexDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// ours: finds a character in a string (inlined by the compiler at its call sites, as in the game)
static inline const char* findChar(const char* s, char c) {
    while (s && *s && *s != c) {
        ++s;
    }
    return s;
}

// ours: a 64-bit absolute value (inlined by the compiler at its call sites, as in the game)
static inline int64_t hkAbs64(int64_t v) {
    return v < 0 ? -v : v;
}

int hclProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = HK_CLOTH_KEYCODE;

    flyingColors = false;
    int result = 0;

    uint32_t rawVal;
    uint32_t clientHash;
    bool keyValid = false;

    if (keycode[0] == '0' && keycode[1] == 'x') {
        clientHash = 0xffffffffu;
        rawVal = 0xffffffffu;
        int digit = hexDigit(keycode[2]);
        const char* cursor = keycode + 3;
        while (digit >= 0) {
            rawVal = rawVal * 16 + digit;
            digit = hexDigit(*cursor++);
        }

        char sep = cursor[-1];
        if (sep == ':' || (sep == '-' && cursor[0] == '0' && cursor[1] == 'x')) {
            digit = hexDigit(cursor[2]);
            cursor += 3;
            while (digit >= 0) {
                clientHash = clientHash * 16 + digit;
                digit = hexDigit(*cursor++);
            }
            keyValid = (rawVal != 0 && clientHash != 0);
        }
    }

    if (!keyValid) {
        hkErrorMessage(string_2319);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(string_2319);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(string_2319);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0x16d5ce4eu) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(string_2320);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(string_2320);
            return 2;
        }
        if (timeRemaining > 0 && timeRemaining < 3375) result = 3;
    }

    size_t dateOffset = 22;
    if (isEval) {
        dateOffset = 11;
    }
    int date[3] = { 0, 0, 0 };
    int64_t i = 0;
    int* cur = date;
    const char* dateStr = keycode + dateOffset;
    for (; i < 10; ++i) {
        if (dateStr[i] == '.') {
            break;
        }
        if (dateStr[i] == '-') {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + (dateStr[i] - '0');
    }

    date[0] -= 1970;

    int daysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] / 400 + date[0] * 365 - date[0] / 100 + date[0] / 4;
    int64_t totalDays = static_cast<int64_t>(days) + daysBeforeMonth[date[1] - 1] + (date[2] - 1);
    int64_t totalFromStr = (totalDays * 86400) >> 8;

    if (hkAbs64(totalFromStr - static_cast<int64_t>(expiryVal)) > 1012) {
        hkErrorMessage(string_2320);
        return 2;
    }

    if (!isEval) {
        uint32_t total = 0;
        if (*clientID != '\0') {
            do {
                ++clientID;
                total = total * 23 + static_cast<int>(*clientID);
            } while (*clientID != '\0');
        }
        total ^= 0x16d5ce4eu;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(string_2319);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}
}   // namespace ns_hclProcessFlyingColors

// @f4 0x141ebffe0
namespace ns_hclCheckKeycode {
// Does nothing (an empty override or callback).
void hclCheckKeycode_hclSimulateOperatorCpu()
{
}
}   // namespace ns_hclCheckKeycode

// @f4 0x141ebfff0
namespace ns_hkMath_abs_int64 {
// Returns the absolute value of a 64-bit integer.
int64_t hkMath_abs_int64(int64_t value)
{
    return value < 0 ? -value : value;
}
}   // namespace ns_hkMath_abs_int64
