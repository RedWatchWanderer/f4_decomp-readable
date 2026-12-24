// Functions of shared/formcomponents/BGSPreviewTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429a2a00
namespace ns_init_DefaultPreviewTransform {
extern unsigned char DefaultPreviewTransform[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultPreviewTransform();

void init_DefaultPreviewTransform()
{
    BGSDefaultObject_ctor(DefaultPreviewTransform, "DefaultPreviewTransform_DO", 7, "This transform is the one used for preview on all forms which do not have a hand tagged transform.");
    atexit_atonexit(atexit_DefaultPreviewTransform);
}
}   // namespace ns_init_DefaultPreviewTransform

// @f4 0x142b52960
namespace ns_atexit_DefaultPreviewTransform {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultPreviewTransform;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultPreviewTransform() { BGSDefaultObject_dtor(&DefaultPreviewTransform); }
}   // namespace ns_atexit_DefaultPreviewTransform
