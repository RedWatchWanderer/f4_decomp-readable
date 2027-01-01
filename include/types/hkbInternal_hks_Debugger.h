// hkbInternal::hks::Debugger: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class Breakpoint; class DebugInstance; struct Method; struct cclosure; }}

namespace hkbInternal { namespace hks {
class Debugger
{
public:
    // src: PC_PDB_2019
    enum RunMode
    {
        RUN_CONTINUE,
        RUN_STEP_IN,
        RUN_STEP_OUT,
        RUN_STEP_OVER,
    };

    virtual void OnRegisterCallBack(hkbInternal::hks::DebugInstance *);
    virtual void OnUnRegisterCallBack(hkbInternal::hks::DebugInstance *);
    virtual bool OnPollCallback(hkbInternal::hks::DebugInstance *);
    virtual void OnTick(hkbInternal::hks::DebugInstance *);
    virtual void OnFileLoadCallback(hkbInternal::hks::DebugInstance *, const char *);
    virtual void OnLoadNamedStringCallback(hkbInternal::hks::DebugInstance *, const char *, unsigned __int64, const char *, char *, unsigned __int64);
    virtual bool OnPrintCallBack(hkbInternal::hks::DebugInstance *, int);
    virtual int OnPausedCallBack(hkbInternal::hks::DebugInstance *, const char *, int);
    virtual int OnSteppingCallBack(hkbInternal::hks::DebugInstance *, const char *, int);
    virtual bool OnCFunctionCallBack(hkbInternal::hks::DebugInstance *, const hkbInternal::hks::cclosure *);
    virtual int OnBreakpointCallBack(hkbInternal::hks::DebugInstance *, const hkbInternal::hks::Breakpoint *);
    virtual int OnLuaExceptionCallBack(hkbInternal::hks::DebugInstance *, const char *, int, const int, const char *);
    virtual void OnRuntimeProfileStatsCallBack(hkbInternal::hks::DebugInstance *, void *);   // hkbInternal::hks::DebugInstance::RuntimeProfilerStats *
    virtual void OnMethodCreated(hkbInternal::hks::DebugInstance *, hkbInternal::lua_State *, hkbInternal::hks::Method *);
    virtual void OnMethodReleased(hkbInternal::hks::DebugInstance *, hkbInternal::lua_State *, hkbInternal::hks::Method *);
    virtual int OnLuaAssertionCallBack(hkbInternal::hks::DebugInstance *, const char *, int, const char *);
    virtual void SendValidateBreakpoint(hkbInternal::hks::Breakpoint *, bool);
    virtual void Release();
    virtual ~Debugger();
    virtual int isActive() const;
};
}}   // namespace hkbInternal::hks
