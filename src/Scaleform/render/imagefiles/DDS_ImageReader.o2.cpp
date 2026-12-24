// Functions of Scaleform/render/imagefiles/DDS_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b37e10
namespace ns_init_Scaleform_Render_DDS_FileReader_Instance {
void atexit_Scaleform_Render_DDS_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_DDS_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_DDS_FileReader_Instance);
}
}   // namespace ns_init_Scaleform_Render_DDS_FileReader_Instance

// @f4 0x142c01ba0
namespace ns_atexit_Scaleform_Render_DDS_FileReader_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_DDS_FileReader_Instance;

void atexit_Scaleform_Render_DDS_FileReader_Instance()
{
    Scaleform_Render_DDS_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_DDS_FileReader_Instance
