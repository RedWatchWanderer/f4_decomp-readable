// Functions of Havok/behavior/custom/modifier/bsinterpvalue/BSInterpValueModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f68800
namespace ns_BSInterpValueModifier_ctor_void {
extern "C" uint8_t BSInterpValueModifier_vftable[];

extern "C" void hkbNode_ctor_hkbNodeType(void* self, uint32_t size);

// src: RTTI (??_7BSInterpValueModifier@@6B@)
struct BSInterpValueModifier
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint64_t m_uFlags30;  // 0x30
    uint8_t m_auGap38[0x18];
    uint8_t m_bEnabled;   // 0x50
    uint8_t m_auGap51[7];
    void* m_pField58;     // 0x58
    void* m_pField60;     // 0x60
    uint32_t m_uField68;  // 0x68
};

// src: reasoned name — initialises the interpolation value modifier.
BSInterpValueModifier* BSInterpValueModifier_ctor_void(BSInterpValueModifier* self)
{
    hkbNode_ctor_hkbNodeType(self, 0x70);
    self->m_pVtable = BSInterpValueModifier_vftable;
    self->m_bEnabled = 1;
    self->m_pField58 = NULL;
    self->m_pField60 = NULL;
    self->m_uField68 = 0;
    self->m_uFlags30 |= 2;
    return self;
}
}   // namespace ns_BSInterpValueModifier_ctor_void

// @f4 0x141f68850
namespace ns_BSInterpValueModifier_ctor_hkFinishLoadedObjectFlag {
// Stand-in for BSInterpValueModifier's base class; its constructor is hkbNode_ctor_hkFinishLoadedObjectFlag.
class BSInterpModifierBase_hkbNode_ctor_hkFinishLoadedObjectFlag
{
public:
    BSInterpModifierBase_hkbNode_ctor_hkFinishLoadedObjectFlag() throw();
    virtual ~BSInterpModifierBase_hkbNode_ctor_hkFinishLoadedObjectFlag();

    char pad08[0x30 - 0x8];
    uint64_t flags;             // 0x30
    char pad38[0x43 - 0x38];
    uint8_t interpMode;         // 0x43
};

struct InterpOptions
{
    int interpolate;
};

// src: RTTI (??_7BSInterpValueModifier@@6B@)
class BSInterpValueModifier : public BSInterpModifierBase_hkbNode_ctor_hkFinishLoadedObjectFlag
{
public:
    BSInterpValueModifier(InterpOptions options);
    virtual ~BSInterpValueModifier();
};

BSInterpValueModifier::BSInterpValueModifier(InterpOptions options)
{
    flags |= 2;
    if (options.interpolate)
        interpMode = 0x70;
}
}   // namespace ns_BSInterpValueModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f68890
namespace ns_BSInterpValueModifier_isValid {
class BSInterpValueModifier;

bool BSInterpValueModifier_isValid(const BSInterpValueModifier*)
{
    return true;
}
}   // namespace ns_BSInterpValueModifier_isValid

// @f4 0x141f688a0
namespace ns_BSInterpValueModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSInterpValueModifier_ctor_BSInterpValueModifier(void* mem, void* arg);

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
    void* mem = router->m_heap->blockAlloc(0x70);
    return mem ? BSInterpValueModifier_ctor_BSInterpValueModifier(mem, arg) : 0;
}
}   // namespace ns_BSInterpValueModifier_cloneNode

// @f4 0x141f688f0
namespace ns_BSInterpValueModifier_activate {
// Modifier that interpolates a value over time.
struct BSInterpValueModifier
{
    uint8_t pad00[0x68];
    uint32_t state;  // 0x68

    void activate();
};

// Resets the interpolation state.
void BSInterpValueModifier::activate()
{
    state = 0;
}
}   // namespace ns_BSInterpValueModifier_activate

// @f4 0x141f68900
namespace ns_BSInterpValueModifier_update {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbVariableBindingSet;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject {
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, hkReal timestep);

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode {
    hkBool m_enable;
    hkBool m_padModifier[3];
};

namespace BSCustomUtils {
float CalcTimeDeltaAdjustedGain(float gain, float timeDelta);
}

class BSInterpValueModifier : public hkbModifier {
public:
    void update(const hkbContext& context, hkReal timestep) override;

private:
    hkReal m_source;
    hkReal m_target;
    hkReal m_result;
    hkReal m_gain;
    hkReal m_timeStep;
};

static_assert(sizeof(hkbModifier) == 0x58, "Modifier base layout");
static_assert(sizeof(BSInterpValueModifier) == 0x70, "Interpolation modifier layout");

// src: PC_PDB_2019 0x141f68900
void BSInterpValueModifier::update(const hkbContext&, hkReal timestep)
{
    const hkReal source = m_source;
    m_timeStep = timestep;
    m_result = BSCustomUtils::CalcTimeDeltaAdjustedGain(m_gain, timestep) * (m_target - source) + source;
}
}   // namespace ns_BSInterpValueModifier_update

// @f4 0x141f68950
namespace ns_BSInterpValueModifier_ctor_BSInterpValueModifier {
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
	unsigned int u68;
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
	unsigned int u68;
};

extern void* hkbModifier_vftable[];
extern void* BSInterpValueModifier_vftable[];
void hkbNode_ctor_hkbNode();

Object* BSInterpValueModifier_ctor_BSInterpValueModifier(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_hkbNode();
	apThis->pVtable = hkbModifier_vftable;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = BSInterpValueModifier_vftable;
	apThis->u58 = apArg1->u58;
	apThis->u5c = apArg1->u5c;
	apThis->u60 = apArg1->u60;
	apThis->u64 = apArg1->u64;
	unsigned int v0 = apArg1->u68;
	apThis->u30 = apThis->u30 | 2;
	apThis->u68 = v0;
	return apThis;
}
}   // namespace ns_BSInterpValueModifier_ctor_BSInterpValueModifier

// @f4 0x141f689d0
namespace ns_BSInterpValueModifier_operator_new {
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
void* BSInterpValueModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSInterpValueModifier_operator_new

// @f4 0x141f68a00
namespace ns_BSInterpValueModifier_operator_delete {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSInterpValueModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSInterpValueModifier_operator_delete

// @f4 0x141f68a50
namespace ns_BSInterpValueModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSInterpValueModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSInterpValueModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 112 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSInterpValueModifier_scalar_deleting_dtor
