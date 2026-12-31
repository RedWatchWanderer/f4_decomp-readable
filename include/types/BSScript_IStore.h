// BSScript::IStore: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSStorage.h"

class BSFixedString;

namespace BSScript {
class IStore : public BSStorage
{
public:
    virtual ~IStore();
    virtual bool Open(const char *);
    virtual void Close();
    virtual const BSFixedString &StoreName() const;
    virtual bool GetIsOpen() const;
    virtual bool GetIsGood() const;
    virtual bool GetIsEOS() const;
};
}   // namespace BSScript
