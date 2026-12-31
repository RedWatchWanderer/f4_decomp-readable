// BSScript::LinkerProcessor: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSScript_IObjectProcessor.h"

namespace BSScript {
class LinkerProcessor : public BSScript::IObjectProcessor
{
public:
    virtual ~LinkerProcessor();
};
}   // namespace BSScript
