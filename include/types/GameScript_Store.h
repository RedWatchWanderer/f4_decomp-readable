// GameScript::Store: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSScript_IStore.h"

namespace GameScript {
class Store : public BSScript::IStore
{
public:
    virtual ~Store();
};
}   // namespace GameScript
