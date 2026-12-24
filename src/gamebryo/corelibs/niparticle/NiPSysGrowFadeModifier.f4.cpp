// Functions of gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c738c0
namespace ns_NiPSysGrowFadeModifier_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
extern __declspec(thread) unsigned int etMemContextS_2;
struct TagScope {unsigned old;TagScope(unsigned tag):old(etMemContextS_2){etMemContextS_2=tag;}~TagScope(){etMemContextS_2=old;}};
struct Clone;
struct UnknownBase_NiPSysModifier_ctor_void {virtual void slot0();
int field8;
int fieldc;
int field10;
int field14;
int field18;
int field1c;
int field20;
int field24;
int field28;
int field2c;
UnknownBase_NiPSysModifier_ctor_void() throw();void NiPSysModifier_CopyMembers(UnknownBase_NiPSysModifier_ctor_void*,Clone*);};
struct NiPSysGrowFadeModifier: UnknownBase_NiPSysModifier_ctor_void {virtual void slot0();float a;short b;float c;short d;float e;
 NiPSysGrowFadeModifier() throw():a(0),b(0),c(0),d(0),e(0){}
 UnknownBase_NiPSysModifier_ctor_void* CreateClone(Clone*);
};
UnknownBase_NiPSysModifier_ctor_void* NiPSysGrowFadeModifier::CreateClone(Clone* clone){
 TagScope scope(0x3e);
 if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
 void* memory=MemoryManager_Instance_cbuffer.Allocate(sizeof(NiPSysGrowFadeModifier),0,false);
 NiPSysGrowFadeModifier* p=memory?new(memory)NiPSysGrowFadeModifier:0;
 NiPSysModifier_CopyMembers(p,clone);
 p->a=a;p->b=b;p->c=c;p->d=d;p->e=e;
 return p;
}
}   // namespace ns_NiPSysGrowFadeModifier_CreateClone

// @f4 0x141c73c40
namespace ns_NiPSysGrowFadeModifier_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
// src: RTTI
class NiPSysModifier : public NiObject {
protected:
    // NiPSysModifier::NiPSysModifier  // src: PC_PDB_2019 0x141c65180
    NiPSysModifier();
    uint8_t pad010[0x20];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysGrowFadeModifier : public NiPSysModifier {
public:
    NiPSysGrowFadeModifier() : field030(0), field034(0), field038(0), field03c(0), field040(0.0f) {}
    static NiObject* CreateObject();

    uint32_t field030;  // src: reasoned (+0x30)
    uint16_t field034;  // src: reasoned (+0x34)
    uint8_t unk036;  // src: reasoned (not set by the constructor)
    uint8_t unk037;  // src: reasoned (not set by the constructor)
    uint32_t field038;  // src: reasoned (+0x38)
    uint16_t field03c;  // src: reasoned (+0x3c)
    uint8_t unk03e;  // src: reasoned (not set by the constructor)
    uint8_t unk03f;  // src: reasoned (not set by the constructor)
    float field040;  // src: reasoned (+0x40)
    uint32_t unk044;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c73c40
NiObject* NiPSysGrowFadeModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiPSysGrowFadeModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysGrowFadeModifier;
    }
    return 0;
}
}   // namespace ns_NiPSysGrowFadeModifier_CreateObject

// @f4 0x141c73d00
namespace ns_NiPSysGrowFadeModifier_ctor_char_float_u_short_float_u_short_float {
struct Object;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	float f30;
	unsigned short u34;
	char pad36[0x2];
	float f38;
	unsigned short u3c;
	char pad3e[0x2];
	float f40;
};

extern void* NiPSysGrowFadeModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString_u_int(Object*, const BSFixedString&, unsigned int);

Object* NiPSysGrowFadeModifier_ctor_char_float_u_short_float_u_short_float(Object* apThis, const char* apArg1, float afArg2, unsigned short auiArg3, float afArg4, unsigned short auiArg5, float afArg6)
{
	NiPSysModifier_ctor_BSFixedString_u_int(apThis, BSFixedString(apArg1), 0xbb8);
	apThis->u34 = (unsigned short)((unsigned short)auiArg3);
	apThis->f30 = afArg2;
	apThis->f38 = afArg4;
	apThis->pVtable = NiPSysGrowFadeModifier_vftable;
	apThis->f40 = afArg6;
	apThis->u3c = (unsigned short)((unsigned short)auiArg5);
	return apThis;
}
}   // namespace ns_NiPSysGrowFadeModifier_ctor_char_float_u_short_float_u_short_float
