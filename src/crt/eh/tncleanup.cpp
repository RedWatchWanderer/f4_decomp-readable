// Functions of crt/eh/tncleanup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142936e84
namespace ns_clean_type_info_names {
extern "C" void __clean_type_info_names_internal(void* apRoot);
extern char type_info_root_node;

void clean_type_info_names()
{
    __clean_type_info_names_internal(&type_info_root_node);
}
}   // namespace ns_clean_type_info_names
