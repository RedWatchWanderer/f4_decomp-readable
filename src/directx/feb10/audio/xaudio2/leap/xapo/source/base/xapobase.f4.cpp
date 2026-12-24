// Functions of directx/feb10/audio/xaudio2/leap/xapo/source/base/xapobase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b00fbc
namespace ns_CXAPOBase_dtor {
struct XAPO_REGISTRATION_PROPERTIES;

struct CXAPOBase_ {
    void* pVtable;
    const XAPO_REGISTRATION_PROPERTIES* m_pRegistrationProperties;
    void* m_pfnMatrixMixFunction;
    float* m_pfl32MatrixCoefficients;
    unsigned int m_nSrcFormatType;
    int m_fIsScalarMatrix;
    int m_fIsLocked;
    long m_lReferenceCount;
};

extern "C" { extern void (*imp_CoTaskMemFree)(void*); }

// src: PC_PDB_2019 0x141b00fbc
void CXAPOBase_dtor(CXAPOBase_* apThis) {
    if (apThis->m_pfl32MatrixCoefficients != 0) {
        imp_CoTaskMemFree(apThis->m_pfl32MatrixCoefficients);
        apThis->m_pfl32MatrixCoefficients = 0;
    }
}
}   // namespace ns_CXAPOBase_dtor
