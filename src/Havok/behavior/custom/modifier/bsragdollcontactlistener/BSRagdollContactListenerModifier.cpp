// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f71d50
namespace ns_BSRagdollContactListenerModifier_ctor_void {
class __declspec(novtable) hkbModifier {
public:
    __forceinline explicit hkbModifier(uint32_t type) {
        hkbNode_ctor_hkbNodeType(type);
        enable = true;
    }
    virtual ~hkbModifier();

    void hkbNode_ctor_hkbNodeType(uint32_t type);

    uint8_t unk08[0x28];
    uint64_t flags;
    uint8_t unk38[0x18];
    bool enable;
    uint8_t pad51[7];
};

struct ContactListenerState {
    __forceinline ContactListenerState() : contactEvent(0xffffffff), bones(0), payload(0), throwEvent(false) {}

    uint32_t contactEvent;
    uint32_t pad04;
    void* bones;
    void* payload;
    bool throwEvent;
};

class BSRagdollContactListenerModifier : public hkbModifier {
public:
    __forceinline BSRagdollContactListenerModifier() : hkbModifier(0x77) {
        flags |= 2;
    }
    virtual ~BSRagdollContactListenerModifier();

    BSRagdollContactListenerModifier* BSRagdollContactListenerModifier_ctor_void();

    ContactListenerState state;
};

// Constructs the modifier in place.
BSRagdollContactListenerModifier* BSRagdollContactListenerModifier::BSRagdollContactListenerModifier_ctor_void() {
    this->BSRagdollContactListenerModifier::BSRagdollContactListenerModifier();
    return this;
}
}   // namespace ns_BSRagdollContactListenerModifier_ctor_void

// @f4 0x141f71da0
namespace ns_BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag {
// BSRagdollContactListenerModifier vtable.  src: RTTI (??_7BSRagdollContactListenerModifier@@6B@)
extern "C" char BSRagdollContactListenerModifier_vftable[];

// The base node constructor.  src: traced callee
extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, int nArg);

// The constructor argument record.  src: reasoned name
struct ModifierInit {
    int m_nValue;   // +0x00
};

// The ragdoll contact listener modifier.  src: RTTI (BSRagdollContactListenerModifier)
struct BSRagdollContactListenerModifier {
    void* m_pVTable;              // +0x00
    uint8_t m_pad08[0x28];
    volatile uint64_t m_uFlags30; // +0x30
    uint8_t m_pad38[0x0b];
    uint8_t m_ucField43;          // +0x43
    uint8_t m_pad44[0x2c];
    uint8_t m_ucField70;          // +0x70
};

// Initialises the modifier.  src: RTTI (BSRagdollContactListenerModifier)
BSRagdollContactListenerModifier* BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag(
    BSRagdollContactListenerModifier* self, ModifierInit arg)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, arg.m_nValue);

    self->m_pVTable = BSRagdollContactListenerModifier_vftable;
    self->m_ucField70 = 0;
    self->m_uFlags30 |= 2;

    if (arg.m_nValue)
        self->m_ucField43 = 0x77;

    return self;
}
}   // namespace ns_BSRagdollContactListenerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f71de0
namespace ns_BSRagdollContactListenerModifier_dtor {
class Shared
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};


class hkBase_hkbNode_dtor
{
public:
    virtual ~hkBase_hkbNode_dtor() throw();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
    char pad10[0x50];
};

// src: RTTI
class BSRagdollContactListenerModifier : public hkBase_hkbNode_dtor
{
public:
    virtual ~BSRagdollContactListenerModifier() throw();

    Shared* shared60;     // 0x60
    Shared* shared68;     // 0x68
};

BSRagdollContactListenerModifier::~BSRagdollContactListenerModifier() throw()
{
    Shared** p = &shared68;
    if (*p)
        (*p)->Release();
    *p = 0;
    p = &shared60;
    if (*p)
        (*p)->Release();
    *p = 0;
}
}   // namespace ns_BSRagdollContactListenerModifier_dtor

// @f4 0x141f71eb0
namespace ns_BSRagdollContactListenerModifier_collectBindables {
struct Visitor {
    virtual void Visit(void* object);
};

struct Listener {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Accept(Visitor* visitor);
};

// src: RTTI (slot 4 of BSRagdollContactListenerModifier's vtable); the function's name is not known. Lets the visitor
// visit the modifier, then hands it to the modifier's listener (+0x68) when there is one.
void BSRagdollContactListenerModifier_collectBindables(char* object, Visitor* visitor)
{
    visitor->Visit(object);
    Listener* listener = *reinterpret_cast<Listener**>(object + 0x68);
    if (listener) {
        listener->Accept(visitor);
    }
}
}   // namespace ns_BSRagdollContactListenerModifier_collectBindables

// @f4 0x141f71ef0
namespace ns_BSRagdollContactListenerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSRagdollContactListenerModifier_ctor_BSRagdollContactListenerModifier(void* mem, void* arg);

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
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? BSRagdollContactListenerModifier_ctor_BSRagdollContactListenerModifier(mem, arg) : 0;
}
}   // namespace ns_BSRagdollContactListenerModifier_cloneNode

// @f4 0x141f71f40
namespace ns_BSRagdollContactListenerModifier_activate {
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void*, void*, unsigned char);

void BSRagdollContactListenerModifier_activate(void* apArg1, void* apArg2)
{
    BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(apArg2, apArg1, 1);
}
}   // namespace ns_BSRagdollContactListenerModifier_activate

// @f4 0x141f71f60
namespace ns_BSRagdollContactListenerModifier_deactivate {
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void*, void*, int);

void BSRagdollContactListenerModifier_deactivate(void* apArg1, void* apArg2)
{
    BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(apArg2, apArg1, 0);
}
}   // namespace ns_BSRagdollContactListenerModifier_deactivate
