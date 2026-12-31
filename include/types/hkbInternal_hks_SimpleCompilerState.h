// hkbInternal::hks::SimpleCompilerState: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/hkbInternal_hks_CompilerStateInterface.h"

namespace hkbInternal { namespace hks { class CompilerToken; }}

namespace hkbInternal { namespace hks {
class SimpleCompilerState : public hkbInternal::hks::CompilerStateInterface
{
public:
    virtual ~SimpleCompilerState();
    virtual void pushTokenText(const hkbInternal::hks::CompilerToken &);
};
}}   // namespace hkbInternal::hks
