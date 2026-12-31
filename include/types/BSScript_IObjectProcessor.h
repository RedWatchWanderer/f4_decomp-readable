// BSScript::IObjectProcessor: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;
namespace BSScript { struct ILoader; }

namespace BSScript {
class IObjectProcessor
{
public:
    virtual ~IObjectProcessor();
    virtual BSScript::IObjectProcessor *Clone() const;
    virtual void SetLoader(BSScript::ILoader *);
    virtual bool Process(const BSFixedString &);
};
}   // namespace BSScript
