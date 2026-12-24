// Functions of lib/libpng-1.5.13/pngread in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14245c1a0
namespace ns_png_read_update_info {
void png_read_transform_info_2(void*, void*);
void png_read_start_row_2(void*);

void png_read_update_info_2(void* object, void* object2)
{
    if (object != 0) {
        png_read_start_row_2(object);
        png_read_transform_info_2(object, object2);
    }
}
}   // namespace ns_png_read_update_info

// @f4 0x14245c1e0
namespace ns_png_start_read_image {
struct Dummy
{
    int x;
};

void png_read_start_row_2(void*, Dummy);

void png_start_read_image_2(void* obj, Dummy d)
{
    if (obj != 0)
    {
        png_read_start_row_2(obj, d);
    }
}
}   // namespace ns_png_start_read_image
