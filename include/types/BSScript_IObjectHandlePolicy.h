// BSScript::IObjectHandlePolicy: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;

namespace BSScript {
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int, unsigned __int64) const;
    virtual bool GetHandleType(unsigned __int64, unsigned int &) const;
    virtual bool IsHandleLoaded(unsigned __int64) const;
    virtual bool IsHandleObjectAvailable(unsigned __int64) const;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const;
    virtual unsigned __int64 EmptyHandle() const;
    virtual unsigned __int64 GetHandleForObject(unsigned int, const void *) const;
    virtual bool HasParent(unsigned __int64) const;
    virtual unsigned __int64 GetParentHandle(unsigned __int64) const;
    virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64) const;
    virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64) const;
    virtual void *GetObjectForHandle(unsigned int, unsigned __int64) const;
    virtual void PersistHandle(unsigned __int64);
    virtual void ReleaseHandle(unsigned __int64);
    virtual void ConvertHandleToString(unsigned __int64, BSFixedString &) const;
};
}   // namespace BSScript
