// Functions of crt/src/gs_report in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142937370
namespace ns_raise_securityfailure {
extern "C" void __cdecl __crt_debugger_hook(int reserved);
extern "C" LONG __cdecl __crtUnhandledException(EXCEPTION_POINTERS* pointers);
extern "C" void __cdecl __crtTerminateProcess(UINT code);
extern int DebuggerWasPresent;

// Reports the unhandled exception (with the debugger hook), then terminates with STATUS_STACK_BUFFER_OVERRUN.
void raise_securityfailure(EXCEPTION_POINTERS* pointers)
{
    DebuggerWasPresent = IsDebuggerPresent();
    __crt_debugger_hook(1);
    __crtUnhandledException(pointers);
    if (!DebuggerWasPresent) {
        __crt_debugger_hook(1);
    }
    __crtTerminateProcess(0xC0000409);
}
}   // namespace ns_raise_securityfailure

// @f4 0x142937490
namespace ns_report_rangecheckfailure {
struct Value {
    uint64_t x;
};

void* report_securityfailure(uint64_t);

void* report_rangecheckfailure(Value v)
{
    return report_securityfailure(8);
}
}   // namespace ns_report_rangecheckfailure
