#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include "Setting.h"
#include <string>
#include "MemoryManager.h"
#include "GameOperatorNew.h"

namespace BSResource { class Stream; }
namespace BSFaceGenDB { namespace FG { class CoordData; } }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Base>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apRhs);

    T* pPtr;
};

// Files the allocations made while it lives under one memory context (reasoned name).
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


// BSFaceGenDB::`anonymous namespace'::CreateData<CoordData> (name not bound in the symbols).
BSFaceGenDB::FG::CoordData* BSFaceGenDB_CreateData_BSFaceGenDB_FG_CoordData(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, const char* apNameText, std::string& arMagic);

namespace BSFaceGenDB {
namespace FG {
struct DBTraits {
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const* apNameText, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arspCoordData);
};

// src: PC_PDB_2019 0x14066bfa0
void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const* apNameText, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arspCoordData)
{
    MemoryContextScope kContext(0x4f);
    std::string kMagic("FRFG0001");
    arspCoordData = BSFaceGenDB_CreateData_BSFaceGenDB_FG_CoordData(arspStream, apNameText, kMagic);
}
}
}
