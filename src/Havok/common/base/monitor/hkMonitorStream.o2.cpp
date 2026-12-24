// Functions of Havok/common/base/monitor/hkMonitorStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0960
namespace ns_init_hkMonitorStream_m_instance {
extern uint32_t hkMonitorStream_m_instance;
extern uint32_t atexit_hkMonitorStream_m_instance;

void atexit_atonexit(uint32_t* key);

void init_hkMonitorStream_m_instance()
{
    uint32_t key = TlsAlloc();
    hkMonitorStream_m_instance = key;
    atexit_atonexit(&atexit_hkMonitorStream_m_instance);
}
}   // namespace ns_init_hkMonitorStream_m_instance
