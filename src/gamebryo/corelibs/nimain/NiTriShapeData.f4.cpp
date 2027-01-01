// Functions of gamebryo/corelibs/nimain/NiTriShapeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bd5e70  gamebryo/corelibs/nimain/NiTriShapeData.cpp:197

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
class NiTriBasedGeomData : public NiObject {
protected:
    // NiTriBasedGeomData::NiTriBasedGeomData  // src: PC_PDB_2019 0x141bdb180
    NiTriBasedGeomData();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData() : m_uiTriListLength(0), m_pusTriList(0) {}
    static NiObject* CreateObject();

    uint32_t m_uiTriListLength;  // src: reasoned (+0x80)
    uint32_t unk084;  // src: reasoned (not set by the constructor)
    void* m_pusTriList;  // src: reasoned (+0x88)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd5e70
NiObject* NiTriShapeData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiTriShapeData), 0, false);
    if (memory) {
        return new (memory) NiTriShapeData;
    }
    return 0;
}
