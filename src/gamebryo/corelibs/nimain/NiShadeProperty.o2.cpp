// Functions of gamebryo/corelibs/nimain/NiShadeProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142bfe0e0
namespace ns_atexit_NiShadeProperty_ms_spDefault {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NiShadeProperty_ms_spDefault;

void atexit_NiShadeProperty_ms_spDefault()
{
    RefObject* object = NiShadeProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiShadeProperty_ms_spDefault
