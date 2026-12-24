// Functions of Havok/physics/internal/dynamics/motion/hknpMotionUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141754140
namespace ns_hkArrayBase_hknpSolverSumVelocity_setSize {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x141754140 (void hkArrayBase<class hknpSolverSumVelocity>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hknpSolverSumVelocity
{
    uint8_t unknown000[0x20];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpSolverSumVelocity>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpSolverSumVelocity_setSize

// @f4 0x1417541a0
namespace ns_hkArrayBase_hknpSolverVelocity_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417541a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpSolverVelocity_setSize

// @f4 0x1417548c0
namespace ns_hknpSpaceSplitter_getCellIdx {
// src: PC_PDB_2019 0x1417548c0
class hkVector4f;

// src: RTTI
class hknpSpaceSplitter
{
public:
    int getCellIdx(hkVector4f const& pos) const;

    char pad00[0x18];
    unsigned int m_type;
};

// src: PC_PDB_2019 0x1417779c0
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(hkVector4f const& pos, int* res) const;  // src: PC_PDB_2019 0x1417779c0
};

// src: PC_PDB_2019 0x141777810
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    void getCellIdxImpl(hkVector4f const& pos, int* res) const;  // src: PC_PDB_2019 0x141777810
};

// src: PC_PDB_2019 0x1417548c0
int hknpSpaceSplitter::getCellIdx(hkVector4f const& pos) const
{
    int res = 0;
    if (m_type == 0)
    {
        // A single cell: every position maps to cell zero.
        res = 0;
    }
    else if (m_type == 1)
    {
        static_cast<hknpDynamicSpaceSplitter const*>(this)->getCellIdxImpl(pos, &res);
    }
    else if (m_type == 2)
    {
        static_cast<hknpGridSpaceSplitter const*>(this)->getCellIdxImpl(pos, &res);
    }
    return res;
}
}   // namespace ns_hknpSpaceSplitter_getCellIdx

// @f4 0x141754bc0
namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141754bc0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141754bc0
template <>
void hkArray<Elem, Alloc_141754bc0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141754bc0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpSolverSumVelocity_hkContainerHeapAllocator_setSize

// @f4 0x141754c20
namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hknpSolverVelocity { float v[8]; };

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void reserve(int n)
	{
		const int capacity = getCapacity();
		if (capacity < n) {
			const int cap2 = 2 * capacity;
			const int newSize = (n < cap2) ? cap2 : n;
			hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
		}
	}
	void setSize(int size);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141754c20
template <>
void hkArray<hknpSolverVelocity, hkContainerHeapAllocator>::setSize(int size)
{
	reserve(size);
	m_size = size;
}
}   // namespace ns_hkArray_hknpSolverVelocity_hkContainerHeapAllocator_setSize

// @f4 0x141754d50
namespace ns_hknpMotionManager_updateCellIdx {
// Havok: moves a motion to another grid cell, re-registering it if it is active and marking its attached bodies.

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hknpBodyId {
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 serialAndIndex) : m_serialAndIndex(serialAndIndex) {}

    hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;  // src: Havok
};

// src: Havok (class name)
class hknpBody {
public:
    enum FlagsEnum {
        IS_ACTIVE = 1 << 3  // src: Havok
    };

    hkBool32 isActive() const { return m_flags & IS_ACTIVE; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    hkUint32 m_flags;  // src: Havok
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    hknpBodyId m_nextAttachedBodyId;  // src: reasoned name
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

// src: Havok (class name)
class hknpBodyManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    hkArray<hknpBody> m_bodies;  // src: reasoned name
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
    hkArray<hkUint8> m_bodyCellIndices;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hknpMotionId {
    hkUint32 m_serialAndIndex;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hknpMotion {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    hknpBodyId m_firstAttachedBodyId;  // src: reasoned name
    hkUint32 m_solverId;               // src: reasoned name
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    hkUint8 m_cellIndex;  // src: reasoned name
    hkUint8 unk3F;
};

// src: PC_PDB_2019 (class name)
class hknpMotionManager {
public:
    // src: PC_PDB_2019 0x14175fd10
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
    // src: PC_PDB_2019 0x14175fd80
    void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    void updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hkUint8 newCellIndex);

    hknpBodyManager* m_bodyManager;  // src: reasoned name
};

// src: PC_PDB_2019 0x141754d50
void hknpMotionManager::updateCellIdx(hknpMotion& motion, hknpMotionId motionId, hkUint8 newCellIndex)
{
    if (newCellIndex != motion.m_cellIndex) {
        if (motion.m_solverId != 0 && motion.m_solverId != 0x7fffffff) {
            removeActiveMotion(motion, motionId);
            motion.m_cellIndex = newCellIndex;
            addActiveMotion(motion, motionId);
        } else {
            motion.m_cellIndex = newCellIndex;
        }

        hknpBodyManager* bodyManager = m_bodyManager;
        hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
        hknpBodyId bodyId = firstBodyId;
        do {
            hknpBody& body = bodyManager->m_bodies[bodyId.value()];
            if (body.isActive()) {
                bodyManager->m_bodyCellIndices[bodyId.value()] = newCellIndex;
            }
            body.m_flags |= 0x1000;
            bodyId = body.m_nextAttachedBodyId;
        } while (bodyId.value() != firstBodyId.value());
    }
}
}   // namespace ns_hknpMotionManager_updateCellIdx
