// GameScript::BaseHandleReaderWriter: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSScript_IHandleReaderWriter.h"

class BSStorage;

namespace GameScript {
class BaseHandleReaderWriter : public BSScript::IHandleReaderWriter
{
public:
    virtual ~BaseHandleReaderWriter();
    virtual bool WriteFormID(BSStorage &, unsigned int) const;
    virtual bool ReadFormID(const BSStorage &, unsigned int &) const;
};
}   // namespace GameScript
