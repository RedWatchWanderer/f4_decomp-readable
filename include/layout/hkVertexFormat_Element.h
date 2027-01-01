// hkVertexFormat::Element: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkEnum_ComponentType.h"
#include "layout/hkEnum_ComponentUsage.h"
#include "layout/hkFlags_HintFlags.h"

namespace layout {
struct hkVertexFormat_Element
{
    hkEnum_ComponentType m_dataType;   // 0x00
    unsigned char m_numValues;   // 0x01
    hkEnum_ComponentUsage m_usage;   // 0x02
    unsigned char m_subUsage;   // 0x03
    hkFlags_HintFlags m_flags;   // 0x04
    char pad05[0x3];
};   // 0x8
}
