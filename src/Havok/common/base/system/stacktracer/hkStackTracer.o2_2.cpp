// Functions of Havok/common/base/system/stacktracer/hkStackTracer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcaf0
namespace ns_atexit_stackTracerWin32DataBuf {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION stackTracerWin32DataBuf;
extern bool stackTracerWin32DataBuf_m_lockInitialized;

void atexit_stackTracerWin32DataBuf()
{
    stackTracerWin32DataBuf_m_lockInitialized = false;
    DeleteCriticalSection(&stackTracerWin32DataBuf);
}
}   // namespace ns_atexit_stackTracerWin32DataBuf
