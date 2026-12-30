// Functions of gamebryo/corelibs/nimain/NiFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141bae200
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* fields, uint8_t value) {
    fields[24] = value;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}

// @f4 0x141bae220
struct NiFrustum
{
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    uint8_t m_bOrtho;
};

NiFrustum* NiFrustum_ctor_float(NiFrustum* object, float value000, float value004, float value008, float value00c, float value010, float value014, uint8_t value018)
{
    object->m_fLeft = value000;
    object->m_fRight = value004;
    object->m_fTop = value008;
    object->m_fBottom = value00c;
    object->m_fNear = value010;
    object->m_fFar = value014;
    object->m_bOrtho = value018;
    return object;
}
