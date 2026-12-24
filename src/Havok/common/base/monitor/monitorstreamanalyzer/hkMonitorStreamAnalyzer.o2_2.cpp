// Functions of Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aa61b0
namespace ns_hkStringMap_ctor_hkMonitorStreamAnalyzer {
// src: PC_PDB_2019 0x141aa61b0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

struct hkMonitorStreamAnalyzerPrintByTypeInfo
{
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkMonitorStreamAnalyzerPrintByTypeInfo *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_ctor_hkMonitorStreamAnalyzer

// @f4 0x141aa61d0
namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_hkMonitorStreamColorTable_ColorPair {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void hkStringPtr_ctor_hkStringPtr(void*, void*);

void* hkMonitorStreamColorTable_ColorPair_ctor_hkMonitorStreamColorTable_ColorPair(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_hkStringPtr(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_hkMonitorStreamColorTable_ColorPair

// @f4 0x141aa6200
namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_char_u_int {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void hkStringPtr_ctor_char(void*, void*, int);

void* hkMonitorStreamColorTable_ColorPair_ctor_char_u_int(Object* apArg1, void* apArg2, int apArg3)
{
    hkStringPtr_ctor_char(apArg1, apArg2, apArg3);
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamColorTable_ColorPair_ctor_char_u_int

// @f4 0x141aa62f0
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_ctor {
// src: PC_PDB_2019 0x141aa62f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkMonitorStreamAnalyzer {
struct Node
{
public:
    enum NodeType {};
    Node(hkMonitorStreamAnalyzer::Node*, char const*, hkMonitorStreamAnalyzer::Node::NodeType);
    ~Node();

    uint8_t data[0x98];
};
}


struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8
{
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMonitorStreamAnalyzerPrintByTypeInfo
{
public:
    hkMonitorStreamAnalyzerPrintByTypeInfo();

    hkMonitorStreamAnalyzer::Node m_this;   // 00
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57 m_parents;   // 98 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
    hkArray_hkMonitorStreamAnalyzer_Node_hkContainer_ba57_A8 m_children;   // A8 hkArray<hkMonitorStreamAnalyzer::Node,hkContainerDebugAllocator>
};

hkMonitorStreamAnalyzerPrintByTypeInfo::hkMonitorStreamAnalyzerPrintByTypeInfo()
    : m_this(0, 0, (hkMonitorStreamAnalyzer::Node::NodeType)0), m_parents(), m_children()
{
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_ctor

// @f4 0x141aa6360
namespace ns_hkArray_double_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6360)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_double_hkContainerHeapAllocator_dtor

// @f4 0x141aa63c0
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa63c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerHeapAllocator_dtor

// @f4 0x141aa6420
namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6420)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer

// @f4 0x141aa6480
namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerDebugAllocator_dtor {
// src: PC_PDB_2019 0x141aa6480
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerDebugAllocator_s_alloc;

namespace hkMonitorStreamAnalyzer
{
	class Node
	{
	public:
		~Node();

		char m_pad[152];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa6480
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerDebugAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkMonitorStreamAnalyzer::Node, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkMonitorStreamAnalyzer_Node_hkContainerDebugAllocator_dtor

// @f4 0x141aa6510
namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6510)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkMonitorStream_TimerCommand_hkContainerHeapAllocator_dtor

// @f4 0x141aa6570
namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer_2 {
namespace hkMonitorStreamAnalyzer
{
    struct Node
    {
        ~Node();
    };
}

namespace
{
    struct hkMonitorStreamAnalyzer_TimerCollector
    {
        hkMonitorStreamAnalyzer::Node m_node;
        int64_t m_data08;
        int64_t m_data10;
        int64_t m_data18;
        int64_t m_data20;
        int64_t m_data28;
        int64_t m_data30;
        int64_t m_data38;
        int64_t m_data40;
        int64_t m_data48;
        int64_t m_data50;
        int64_t m_data58;
        int64_t m_data60;
        int64_t m_data68;
        int64_t m_data70;
        int64_t m_data78;
        int64_t m_data80;
        int64_t m_data88;
        int64_t m_data90;
        int64_t m_data98;
        int64_t m_dataA0;
        int64_t m_dataA8;
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get(const void*)
    {
        return hkContainerTempAllocator_s_alloc;
    }
};

template <typename T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141aa6570
template <>
hkArray<hkMonitorStreamAnalyzer_TimerCollector, hkContainerTempAllocator>::~hkArray()
{
    int n = this->m_size;
    hkMonitorStreamAnalyzer_TimerCollector* p = this->m_data;
    while (--n >= 0)
    {
        p[n].m_node.~Node();
    }
    this->m_size = 0;
    if ((this->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& a = hkContainerTempAllocator::get(this);
        a.bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkMonitorStreamAnalyzer_TimerCollector));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer_2

// @f4 0x141aa6600
namespace ns_hkArray_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141aa6600
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkMonitorStreamFrameInfo
{
public:
	hkStringPtr m_name;
	char m_pad[32];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141aa6600
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkMonitorStreamFrameInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkMonitorStreamFrameInfo_hkContainerHeapAllocator_dtor

// @f4 0x141aa6680
namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer_3 {
// src: PC_PDB_2019 0x141aa6680
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct FrameInfo
{
	hkStringPtr m_str;
	char m_pad[32];

	~FrameInfo() {}
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		T* pData = m_data;
		for (int i = m_size - 1; i >= 0; --i)
			pData[i].~T();
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141aa6680
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkArrayIn<FrameInfo, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_hkMonitorStreamAnalyzer_3

// @f4 0x141aa6800
namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6800)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer

// @f4 0x141aa6860
namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa6860)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_2

// @f4 0x141aa68c0
namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141aa68c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hkMonitorStreamAnalyzer_3

// @f4 0x141aa69e0
namespace ns_hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_char_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x141aa6a30
namespace ns_Indenter_dtor_hkMonitorStreamAnalyzer {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerDebugAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void Indenter_dtor_hkMonitorStreamAnalyzer(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Indenter_dtor_hkMonitorStreamAnalyzer

// @f4 0x141aa6bd0
namespace ns_hkMonitorStreamAnalyzer_Node_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMonitorStreamAnalyzer_Node_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x98));
  return;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_operator_new

// @f4 0x141aa6c10
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMonitorStreamAnalyzerPrintByTypeInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x60) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x60)), (uint64_t)(0xb8));
  return;
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_new

// @f4 0x141aa6c40
namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkMonitorStreamFrameInfo_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkMonitorStreamFrameInfo_operator_delete

// @f4 0x141aa6c80
namespace ns_hkMonitorStreamAnalyzer_Node_operator_delete {
// addr: 0x141aa6c80
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkMonitorStreamAnalyzer_Node_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x98);
    }
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_operator_delete

// @f4 0x141aa6cc0
namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Manager
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x60];
    Manager* manager;
};

void hkMonitorStreamAnalyzerPrintByTypeInfo_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Manager* manager = context->manager;
        manager->unk10(object, 0xb8);
    }
}
}   // namespace ns_hkMonitorStreamAnalyzerPrintByTypeInfo_operator_delete

// @f4 0x141aa6d00
namespace ns_hkMonitorStreamFrameInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkMonitorStreamFrameInfo_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkMonitorStreamFrameInfo_operator_delete

// @f4 0x141aa6d40
namespace ns_hkArray_operator_assign_hkMonitorStreamAnalyzer {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141aa6d40
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkMonitorStreamAnalyzer

// @f4 0x141aa6e00
namespace ns_hkMonitorStreamAnalyzer_Node_operator_assign {
// A node of the monitor stream analyzer's timer tree: per-timer values and counts, the children, start time,
// parent, name, flags and type. Assignment copies every member, the fixed arrays element by element.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        enum NodeFlags
        {
            NODE_FLAGS_NONE = 0
        };

        enum
        {
            NUM_VALUES = 12
        };

        Node& operator=(const Node& other);

        hkReal m_value[NUM_VALUES];
        hkUint32 m_count[NUM_VALUES];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

// src: PC_PDB_2019 0x141aa6e00
hkMonitorStreamAnalyzer::Node& hkMonitorStreamAnalyzer::Node::operator=(const Node& other)
{
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_value[i] = other.m_value[i];
    for (unsigned i = 0; i < NUM_VALUES; i++)
        m_count[i] = other.m_count[i];
    m_children = other.m_children;
    m_absoluteStartTime = other.m_absoluteStartTime;
    m_parent = other.m_parent;
    m_name = other.m_name;
    m_userFlags = other.m_userFlags;
    m_totalCallCountForChildren = other.m_totalCallCountForChildren;
    m_type = other.m_type;
    m_flags = other.m_flags;
    return *this;
}
}   // namespace ns_hkMonitorStreamAnalyzer_Node_operator_assign

// @f4 0x141aa6f80
namespace ns_hkMonitorStreamFrameInfo_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

void hkStringPtr_operator_assign_hkStringPtr(void*, void*);

void* hkMonitorStreamFrameInfo_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_operator_assign_hkStringPtr(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    return apArg1;
}
}   // namespace ns_hkMonitorStreamFrameInfo_operator_assign
