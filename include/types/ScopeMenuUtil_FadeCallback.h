// ScopeMenuUtil::FadeCallback: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/IFadeDoneCallback.h"

namespace ScopeMenuUtil {
class FadeCallback : public IFadeDoneCallback
{
public:
    virtual ~FadeCallback();
};
}   // namespace ScopeMenuUtil
