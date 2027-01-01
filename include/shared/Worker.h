#pragma once
#include "f4_common.h"

struct Worker {
    char field_00[0x20];
    void* m_boneFromSkinMeshTransforms_m_data;
    void* field_28;
    void* m_transformSubset_m_data;
    int32_t count;
    char field_3c[0xc];
    char field_48[1];
};
