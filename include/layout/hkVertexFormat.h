// hkVertexFormat: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkVertexFormat_Element.h"

namespace layout {
struct hkVertexFormat
{
    hkVertexFormat_Element m_elements[32];   // 0x00
    int m_numElements;   // 0x100
};   // 0x104
}
