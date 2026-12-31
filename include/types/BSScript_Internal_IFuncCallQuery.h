// BSScript::Internal::IFuncCallQuery: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;
namespace BSScript { class Variable; }

namespace BSScript { namespace Internal {
class IFuncCallQuery
{
public:
    virtual ~IFuncCallQuery();
    virtual bool GetFunctionCallInfo(int &, void *, BSFixedString &, BSScript::Variable &, void *) const;   // BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> &; BSScrapArray<BSScript::Variable> &
};
}}   // namespace BSScript::Internal
