// Functions of crt/eh/amd64/gshandlereh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <excpt.h>
#include <intrin.h>

// @f4 0x142937714
namespace ns_GSHandlerCheck_EH {
struct EXCEPTION_RECORD_142937714
{
    uint32_t ExceptionCode;
    uint32_t ExceptionFlags;
};

struct DISPATCHER_CONTEXT_142937714
{
    uint64_t ControlPc;
    uint64_t ImageBase;
    void* FunctionEntry;
    uint64_t EstablisherFrame;
    uint64_t TargetIp;
    void* ContextRecord;
    void* LanguageHandler;
    void* HandlerData;
};

struct GS_HANDLER_DATA_142937714;

enum EXCEPTION_DISPOSITION_142937714
{
    ExceptionContinueExecution_142937714 = 0,
    ExceptionContinueSearch_142937714 = 1
};

extern "C" void __GSHandlerCheckCommon(void* EstablisherFrame, DISPATCHER_CONTEXT_142937714* DispatcherContext, GS_HANDLER_DATA_142937714* GSHandlerData);
extern "C" EXCEPTION_DISPOSITION_142937714 __CxxFrameHandler3(EXCEPTION_RECORD_142937714* ExceptionRecord, void* EstablisherFrame, void* ContextRecord, DISPATCHER_CONTEXT_142937714* DispatcherContext);

// src: PC_PDB_2019 0x142937714 (the CRT's GS-checking frame handler for functions with C++ exception handling)
extern "C" EXCEPTION_DISPOSITION_142937714 __GSHandlerCheck_EH(EXCEPTION_RECORD_142937714* ExceptionRecord, void* EstablisherFrame, void* ContextRecord, DISPATCHER_CONTEXT_142937714* DispatcherContext)
{
    GS_HANDLER_DATA_142937714* GSHandlerData;
    uint32_t GSUnwindInfo;
    EXCEPTION_DISPOSITION_142937714 Disposition;

    GSHandlerData = (GS_HANDLER_DATA_142937714*)((uint32_t*)DispatcherContext->HandlerData + 1);

    __GSHandlerCheckCommon(EstablisherFrame, DispatcherContext, GSHandlerData);

    GSUnwindInfo = *(uint32_t*)GSHandlerData;
    if (((ExceptionRecord->ExceptionFlags & 0x66) == 0)
            ? (GSUnwindInfo & 1)
            : (GSUnwindInfo & 2))
    {
        Disposition = __CxxFrameHandler3(ExceptionRecord, EstablisherFrame, ContextRecord, DispatcherContext);
    }
    else
    {
        Disposition = ExceptionContinueSearch_142937714;
    }
    return Disposition;
}
}   // namespace ns_GSHandlerCheck_EH
