// Functions of Scaleform/render/Render_DrawableImage_HW in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x1423f67b0
namespace ns_Scaleform_Render_DICommand_Draw_ExecuteDiscard {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	unsigned __int64 u10;
};

struct Type1_8
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

void Scaleform_Render_DrawableImageContext_AddTreeRootToKillList(unsigned __int64, unsigned __int64);

void Scaleform_Render_DICommand_Draw_ExecuteDiscard(Object* apThis)
{
	Scaleform_Render_DrawableImageContext_AddTreeRootToKillList(apThis->p8->ub0, apThis->u10);
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ExecuteDiscard
