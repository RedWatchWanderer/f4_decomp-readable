// Functions of Havok/common/base/monitor/hkMonitorStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc4a0
namespace ns_atexit_hkMonitorStream_m_instance {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

void atexit_hkMonitorStream_m_instance()
{
    hkMonitorStream__m_instance.~hkThreadLocalData();
}
}   // namespace ns_atexit_hkMonitorStream_m_instance
