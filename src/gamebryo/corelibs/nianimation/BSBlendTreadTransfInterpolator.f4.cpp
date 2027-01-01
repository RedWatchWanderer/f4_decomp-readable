// Functions of gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include "types/NiCloningProcess.h"
#include "MemoryManager.h"

// @f4 0x141c2b610  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:40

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
class NiBlendInterpolator : public NiObject {
protected:
    // NiBlendInterpolator::NiBlendInterpolator  // src: PC_PDB_2019 0x141c2aaa0
    NiBlendInterpolator();
    uint8_t pad010[0x38];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() : fCurrLerp(0.0f) {}
    static NiObject* CreateObject();

    float fCurrLerp;  // src: reasoned (+0x48)
    uint32_t unk04c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c2b610
NiObject* BSBlendTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = MemoryManager::Instance().Allocate(sizeof(BSBlendTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSBlendTreadTransfInterpolator;
    }
    return 0;
}

// @f4 0x141c2b6c0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:93
namespace ns_BSBlendTreadTransfInterpolator_CreateClone {

extern __declspec(thread) unsigned int etMemContextS;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiBlendInterpolator : public NiObject {
protected:
    NiBlendInterpolator();
public:
    void CopyMembers(NiBlendInterpolator* clone, NiCloningProcess& process);
    unsigned char baseState[72-sizeof(NiObject)];
};
class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
public:
    BSBlendTreadTransfInterpolator() { fCurrLerp = 0.0f; }
    virtual ~BSBlendTreadTransfInterpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n,0,false); }
    float fCurrLerp;
};
static_assert(sizeof(BSBlendTreadTransfInterpolator) == 80, "class layout");
// src: PC_PDB_2019 0x141c2b6c0
NiObject* BSBlendTreadTransfInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    BSBlendTreadTransfInterpolator* pkObject = new BSBlendTreadTransfInterpolator;
    CopyMembers(pkObject,kCloning);
    pkObject->fCurrLerp = fCurrLerp;
    return pkObject;
}

}   // namespace ns_BSBlendTreadTransfInterpolator_CreateClone
