// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include "NewOverloads.h"

// @f4 0x1428c7b10  bsshader/BSPSysLODModifier.cpp:96
namespace ns_BSPSysLODModifier_CreateClone {
// src: checked FO4 clone template; target RTTI identifies BSPSysLODModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
struct NiCloningProcess;struct Ctor_NiPSysModifier_ctor{virtual ~Ctor_NiPSysModifier_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiPSysModifier_ctor();void NiPSysModifier_CopyMembers(Ctor_NiPSysModifier_ctor*,NiCloningProcess*);};
struct BSPSysLODModifier:Ctor_NiPSysModifier_ctor{float fBeginLODDist,fEndLODDist,fEndEmitScale,fEndSizeScale;BSPSysLODModifier():fBeginLODDist(1.f),fEndLODDist(1.f),fEndEmitScale(1.f),fEndSizeScale(1.f){}virtual ~BSPSysLODModifier();BSPSysLODModifier* CreateClone(NiCloningProcess&);};
BSPSysLODModifier* BSPSysLODModifier::CreateClone(NiCloningProcess& kCloning){Tag tag(0x3b);void* memory=operator new(sizeof(BSPSysLODModifier));BSPSysLODModifier* result=memory?new(memory)BSPSysLODModifier:0;NiPSysModifier_CopyMembers(result,&kCloning);result->fBeginLODDist=fBeginLODDist;result->fEndLODDist=fEndLODDist;result->fEndEmitScale=fEndEmitScale;result->fEndSizeScale=fEndSizeScale;return result;}
}   // namespace ns_BSPSysLODModifier_CreateClone

// @f4 0x1428c7e40  bsshader/BSPSysLODModifier.cpp:111
namespace ns_BSPSysLODModifier_CreateObject {
// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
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
    BSPSysLODModifier() : fBeginLODDist(1.0f), fEndLODDist(1.0f), fEndEmitScale(1.0f), fEndSizeScale(1.0f) {}
    static NiObject* CreateObject();

    float fBeginLODDist;  // src: reasoned (+0x30)
    float fEndLODDist;  // src: reasoned (+0x34)
    float fEndEmitScale;  // src: reasoned (+0x38)
    float fEndSizeScale;  // src: reasoned (+0x3c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x1428c7e40
NiObject* BSPSysLODModifier::CreateObject()
{
    MemoryContextScope context(0x3B);
    return new BSPSysLODModifier;
}
}   // namespace ns_BSPSysLODModifier_CreateObject

// @f4 0x1428c7f00  bsshader/BSPSysLODModifier.cpp:34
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
	float fBeginLODDist;
	float fEndLODDist;
	float fEndEmitScale;
	float fEndSizeScale;
};

extern void* BSPSysLODModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString(Object*, const BSFixedString&, unsigned int);

Object* BSPSysLODModifier_ctor_char(Object* apThis, const char* pcName, float afBeginLODDist, float afEndLODDist, float afEndEmitScale, float afEndSizeScale)
{
	NiPSysModifier_ctor_BSFixedString(apThis, BSFixedString(pcName), 1);
	apThis->fBeginLODDist = afBeginLODDist;
	apThis->pVtable = BSPSysLODModifier_vftable;
	apThis->fEndLODDist = afEndLODDist;
	apThis->fEndEmitScale = afEndEmitScale;
	apThis->fEndSizeScale = afEndSizeScale;
	return apThis;
}
