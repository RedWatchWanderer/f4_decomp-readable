// Functions of Havok/behavior/custom/modifier/bsspeedsampler/BSSpeedSamplerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f75b40
namespace ns_BSSpeedSamplerModifier_ctor_void {
enum hkbNodeType { HKB_NODE_TYPE_BS_SPEED_SAMPLER = 0x7a };

struct hkBool
{
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual void Update();
protected:
    unsigned char nodeBody0[0x30 - 8];
    uint64_t m_flags;                   // 0x30
    unsigned char nodeBody1[0x50 - 0x38];
};

// src: RTTI
class hkbModifier : public hkbNode {
protected:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
    hkBool m_enable;            // 0x50
    hkBool m_padModifier[3];
    char pad54[4];
};

// src: PC_PDB_2019 0x141f75b40
class BSSpeedSamplerModifier : public hkbModifier {
public:
    BSSpeedSamplerModifier();
private:
    int m_state;                // 0x58
    float m_direction;          // 0x5c
    float m_goalSpeed;          // 0x60
    float m_speedOut;           // 0x64
};

BSSpeedSamplerModifier::BSSpeedSamplerModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_SPEED_SAMPLER), m_state(-1), m_direction(0.0f), m_goalSpeed(0.0f), m_speedOut(0.0f)
{
    m_flags |= 2;
}
}   // namespace ns_BSSpeedSamplerModifier_ctor_void

// @f4 0x141f75b90
namespace ns_BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag {
// The modifier's virtual table.  src: reasoned name
extern "C" char BSSpeedSamplerModifier_vftable[];

// Initialises the base modifier.  src: reasoned name
extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* aSelf, int a2);

// The mode passed by value.  src: reasoned name
struct IntRef
{
    int m_value;  // 0x00
};

// The modifier object.  src: reasoned name
struct Self
{
    void* m_pVtbl;           // 0x00
    char pad008[0x28];
    unsigned long long m_u30; // 0x30
    char pad038[0x0b];
    unsigned char m_b43;      // 0x43
};

// Initialises the modifier.
// src: reasoned name
Self* BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag(Self* self, IntRef a2)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, a2.m_value);
    self->m_u30 |= 2;
    self->m_pVtbl = BSSpeedSamplerModifier_vftable;
    if (a2.m_value != 0)
        self->m_b43 = 0x7a;
    return self;
}
}   // namespace ns_BSSpeedSamplerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f75bd0
namespace ns_BSSpeedSamplerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSSpeedSamplerModifier_ctor_BSSpeedSamplerModifier(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? BSSpeedSamplerModifier_ctor_BSSpeedSamplerModifier(mem, arg) : 0;
}
}   // namespace ns_BSSpeedSamplerModifier_cloneNode

// @f4 0x141f75c20
namespace ns_BSSpeedSamplerModifier_update {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (HK_THREAD_LOCAL on Windows: a TLS slot read with TlsGetValue)
template <class T>
class hkThreadLocalData
{
public:
	T getData() const { return (T)(__int64)TlsGetValue(m_slotID); }

	unsigned long m_slotID;
};

class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = (unsigned int)__rdtsc(); }

		unsigned int m_time0;
	};

	static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

	bool memoryAvailable() const { return m_end < m_capacityMinus16; }

	void timerCommand(const char* name)
	{
		if (memoryAvailable())
		{
			TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
			h->m_commandAndMonitor = name;
			h->setTime();
			m_end = (char*)(h + 1);
		}
	}

	char* m_start;              // 00
	char* m_end;                // 08
	char* m_capacity;           // 10
	char* m_capacityMinus16;    // 18
};

class hkbContext;

// src: reasoned (game-side callback the behavior modifier asks for the sampled speed)
class BSSpeedSamplerCallback
{
public:
	virtual ~BSSpeedSamplerCallback();
	virtual float GetSpeed(const hkbContext& arContext, int aiState, float afDirection, float afGoalSpeed);
};

// the registered speed sampler callback
extern BSSpeedSamplerCallback* BSISpeedSamplerDB_pInstanceS;

// src: Havok (hkbNode, layout reduced to its size)
class hkbModifier
{
public:
	virtual ~hkbModifier();
	virtual void update(const hkbContext& arContext, float afTimestep);

	char m_nodeData[0x50];
};

// src: PC_PDB_2019 0x141f75c20
class BSSpeedSamplerModifier : public hkbModifier
{
public:
	virtual void update(const hkbContext& arContext, float afTimestep);

	int m_state;            // 58
	float m_direction;      // 5c
	float m_goalSpeed;      // 60
	float m_speedOut;       // 64
};

// src: PC_PDB_2019 0x141f75c20
void BSSpeedSamplerModifier::update(const hkbContext& arContext, float afTimestep)
{
	hkMonitorStream::getInstance().timerCommand("TtBSSpeedSamplerModifier");
	float fSpeed = m_goalSpeed;
	if (BSISpeedSamplerDB_pInstanceS)
		fSpeed = BSISpeedSamplerDB_pInstanceS->GetSpeed(arContext, m_state, m_direction, fSpeed);
	m_speedOut = fSpeed;
	hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace ns_BSSpeedSamplerModifier_update

// @f4 0x141f75ce0
namespace ns_BSSpeedSamplerModifier_ctor_BSSpeedSamplerModifier {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
};

extern void* hkbModifier_vftable[];
extern void* BSSpeedSamplerModifier_vftable[];
void hkbNode_ctor_hkbNode();

Object* BSSpeedSamplerModifier_ctor_BSSpeedSamplerModifier(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_hkbNode();
	apThis->pVtable = hkbModifier_vftable;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = BSSpeedSamplerModifier_vftable;
	apThis->u58 = apArg1->u58;
	apThis->u5c = apArg1->u5c;
	apThis->u60 = apArg1->u60;
	unsigned int v0 = apArg1->u64;
	apThis->u30 = apThis->u30 | 2;
	apThis->u64 = v0;
	return apThis;
}
}   // namespace ns_BSSpeedSamplerModifier_ctor_BSSpeedSamplerModifier

// @f4 0x141f75d50
namespace ns_BSSpeedSamplerModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSSpeedSamplerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSSpeedSamplerModifier_operator_new

// @f4 0x141f75d80
namespace ns_BSSpeedSamplerModifier_operator_delete {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct AllocatedBlock
{
    const void* vtable;
    uint16_t allocationFlags;
    uint16_t allocationSize;
};

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
};

void BSSpeedSamplerModifier_operator_delete(AllocatedBlock* block, size_t fallbackSize)
{
    const uint16_t size = block->allocationSize;
    if (size != 0xffffu)
        fallbackSize = size;
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockFree(block, static_cast<int32_t>(fallbackSize));
}
}   // namespace ns_BSSpeedSamplerModifier_operator_delete

// @f4 0x141f75dd0
namespace ns_BSSpeedSamplerModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSSpeedSamplerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSSpeedSamplerModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSSpeedSamplerModifier_scalar_deleting_dtor

// @f4 0x141f75e30
namespace ns_BSISpeedSamplerDB_QuerySpeed {
class ValueProvider {
public:
    virtual ~ValueProvider();
    virtual float GetValue(void* object, uint32_t id, float value, float defaultValue);
};

extern ValueProvider* BSISpeedSamplerDB_pInstanceS;

// Asks the installed provider for the value, or returns the default when none is installed.
float BSISpeedSamplerDB_QuerySpeed(void* object, uint32_t id, float value, float defaultValue)
{
    if (BSISpeedSamplerDB_pInstanceS)
        return BSISpeedSamplerDB_pInstanceS->GetValue(object, id, value, defaultValue);
    return defaultValue;
}
}   // namespace ns_BSISpeedSamplerDB_QuerySpeed
