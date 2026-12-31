// hkbInternal::hks::CompilerStateInterface: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace hkbInternal { namespace hks { class CompilerLexer; class CompilerToken; class InternString; }}

namespace hkbInternal { namespace hks {
class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
    virtual void signalError(const char *, const hkbInternal::hks::CompilerToken &);
    virtual void signalError(const char *);
    virtual unsigned int getCurrentLine();
    virtual hkbInternal::hks::InternString *getSourceName();
    virtual unsigned int getLastLine();
    virtual void setLexer(hkbInternal::hks::CompilerLexer *);
    virtual const hkbInternal::hks::CompilerToken &getCurrentToken();
    virtual hkbInternal::hks::CompilerLexer *getLexer() const;
};
}}   // namespace hkbInternal::hks
