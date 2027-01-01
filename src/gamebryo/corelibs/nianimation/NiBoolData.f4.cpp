// Functions of gamebryo/corelibs/nianimation/NiBoolData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c33810  gamebryo/corelibs/nianimation/NiBoolData.cpp:24
namespace ns_NiBoolData_dtor {
extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    __forceinline virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    volatile long refCount;
};

// src: RTTI
class NiBoolData : public NiRefObject {
public:
    __forceinline virtual ~NiBoolData() {
        if (m_pkKeys) {
            void* block = m_pkKeys - 4;
            MemoryManager::Instance().Deallocate(block, false);
        }
    }

    uint64_t unk10;
    uint8_t* m_pkKeys;
};

// Destroys the bool data (non-deleting).
void NiBoolData_dtor(NiBoolData* data) {
    data->NiBoolData::~NiBoolData();
}
}   // namespace ns_NiBoolData_dtor
