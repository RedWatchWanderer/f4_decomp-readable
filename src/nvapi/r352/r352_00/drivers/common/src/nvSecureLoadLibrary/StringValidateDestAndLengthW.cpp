#include "f4_common.h"

// strsafe.h StringValidateDestW
long StringValidateDestW_nvSecureLoadLibrary(const wchar_t* pszDest, size_t cchDest, size_t cchMax);
// strsafe.h StringLengthWorkerW
long StringLengthWorkerW_nvSecureLoadLibrary(const wchar_t* psz, size_t cchMax, size_t* pcchLength);

// src: reasoned name unknown; kept as the placeholder (strsafe.h's StringValidateDestAndLengthW)
long StringValidateDestAndLengthW_nvSecureLoadLibrary(const wchar_t* pszDest, size_t cchDest, size_t* pcchDestLength, size_t cchMax)
{
    long hr;

    hr = StringValidateDestW_nvSecureLoadLibrary(pszDest, cchDest, cchMax);

    if (hr >= 0)
    {
        hr = StringLengthWorkerW_nvSecureLoadLibrary(pszDest, cchDest, pcchDestLength);
    }
    else
    {
        *pcchDestLength = 0;
    }

    return hr;
}
