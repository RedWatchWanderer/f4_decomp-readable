// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x1428c7b10
namespace ns_BSPSysLODModifier_CreateClone {
// src: checked FO4 clone template; target RTTI identifies BSPSysLODModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Clone;struct Ctor_NiPSysModifier_ctor_void{virtual ~Ctor_NiPSysModifier_ctor_void();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiPSysModifier_ctor_void();void NiPSysModifier_CopyMembers(Ctor_NiPSysModifier_ctor_void*,Clone*);};
struct BSPSysLODModifier:Ctor_NiPSysModifier_ctor_void{float field30,field34,field38,field3c;BSPSysLODModifier():field30(1.f),field34(1.f),field38(1.f),field3c(1.f){}virtual ~BSPSysLODModifier();BSPSysLODModifier* CreateClone(Clone&);};
BSPSysLODModifier* BSPSysLODModifier::CreateClone(Clone& clone){Tag tag(0x3b);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(BSPSysLODModifier),0,false);BSPSysLODModifier* result=memory?new(memory)BSPSysLODModifier:0;NiPSysModifier_CopyMembers(result,&clone);result->field30=field30;result->field34=field34;result->field38=field38;result->field3c=field3c;return result;}
}   // namespace ns_BSPSysLODModifier_CreateClone

// @f4 0x1428c7e40
namespace ns_BSPSysLODModifier_CreateObject {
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
class BSPSysLODModifier : public NiPSysModifier {
public:
    BSPSysLODModifier() : field030(1.0f), field034(1.0f), field038(1.0f), field03c(1.0f) {}
    static NiObject* CreateObject();

    float field030;  // src: reasoned (+0x30)
    float field034;  // src: reasoned (+0x34)
    float field038;  // src: reasoned (+0x38)
    float field03c;  // src: reasoned (+0x3c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x1428c7e40
NiObject* BSPSysLODModifier::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSPSysLODModifier), 0, false);
    if (memory) {
        return new (memory) BSPSysLODModifier;
    }
    return 0;
}
}   // namespace ns_BSPSysLODModifier_CreateObject

// @f4 0x1428c7f00
namespace ns_BSPSysLODModifier_ctor_char_float_float_float_float {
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
	float f34;
	float f38;
	float f3c;
};

extern void* BSPSysLODModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString_u_int(Object*, const BSFixedString&, unsigned int);

Object* BSPSysLODModifier_ctor_char_float_float_float_float(Object* apThis, const char* apArg1, float afArg2, float afArg3, float afArg4, float afArg5)
{
	NiPSysModifier_ctor_BSFixedString_u_int(apThis, BSFixedString(apArg1), 1);
	apThis->f30 = afArg2;
	apThis->pVtable = BSPSysLODModifier_vftable;
	apThis->f34 = afArg3;
	apThis->f38 = afArg4;
	apThis->f3c = afArg5;
	return apThis;
}
}   // namespace ns_BSPSysLODModifier_ctor_char_float_float_float_float
