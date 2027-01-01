// Functions of bsscript/BSScriptUnlinkedTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/BSTArrayIterator.h"
#include "BSScrapArray.h"
#include "types/ScrapHeap.h"
#include "MemoryManager.h"

// @f4 0x1427902a0  bscore/BSTArray.h:676
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}



// BSTArrayBase::~BSTArrayBase (shared code, called by placeholder as BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class and member names)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name).  Reasoned fields: object, state and function names, then the line numbers.
        struct FunctionDebugInfo {
            static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

            unsigned int eFunctionType;
            BSFixedString sObjectName;
            BSFixedString sStateName;
            BSFixedString sFunctionName;
            BSScrapArray<unsigned short> InstructionLineNumberA;
        };
    }
}

// src: PC_PDB_2019 0x1427902a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>&);
