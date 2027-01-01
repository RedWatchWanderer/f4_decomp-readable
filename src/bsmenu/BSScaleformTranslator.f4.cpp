// Functions of bsmenu/BSScaleformTranslator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <ctype.h>
#include <wchar.h>
#include <new>
#include "Setting.h"

// @f4 0x1422e74f0  bsmenu/BSScaleformTranslator.cpp:57
// src: PC_PDB_2019 (BSFixedStringWCS, the engine's interned wide string handle; 8 bytes)
class BSFixedStringWCS {
public:
    BSFixedStringWCS();                                         // 0x141b42ac0
    ~BSFixedStringWCS();                                        // 0x141b42c00
    BSFixedStringWCS& operator<<(const wchar_t* apString);      // 0x141b42c10
    const wchar_t* QString() const;                             // 0x141b42d20
    unsigned int QLength() const;                               // 0x141b42eb0

    void* pData;
};

// src: PC_PDB_2019 (BSTranslator, the loaded translation table)
class BSTranslator {
public:
    bool GetTranslation(BSFixedStringWCS& arTranslation, const BSFixedStringWCS& arKey) const;   // 0x142418d90

    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    void* TranslationMap_pTerminator;
    void* pUnk20;
    void* TranslationMap_pTable;
};

namespace Scaleform {
class WStringBuffer;

namespace GFx {
// src: PC_PDB_2019 (Scaleform::GFx::Translator, 0x20 bytes; only what this function uses is declared)
class Translator {
public:
    // src: PC_PDB_2019 (Scaleform::GFx::Translator::TranslateInfo, 32 bytes)
    class TranslateInfo {
    public:
        void SetResult(const wchar_t* apResultText, size_t aLength = (size_t)-1);   // 0x14212f840

        const wchar_t* pKey;                // 0x00
        Scaleform::WStringBuffer* pResult;  // 0x08
        const char* pInstanceName;          // 0x10
        unsigned char Flags;                // 0x18
    };

    virtual ~Translator();
    virtual void Translate(TranslateInfo* ptranslateInfo);

    volatile int RefCount;                  // 0x08
    int StateType;                          // 0x0C
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
};
}
}

// src: PC_PDB_2019 (BSScaleformTranslator, 80 bytes)
class BSScaleformTranslator : public Scaleform::GFx::Translator {
public:
    virtual void Translate(TranslateInfo* ptranslateInfo);

    BSTranslator Translator;                // 0x20
};

// src: PC_PDB_2019 0x1422e74f0
void BSScaleformTranslator::Translate(TranslateInfo* ptranslateInfo)
{
    const wchar_t* pkey = ptranslateInfo->pKey;
    if (pkey[0] != L'$')
        return;

    BSFixedStringWCS kbuff;
    const size_t uiLength = wcslen(pkey);
    const wchar_t* pTail = 0;
    const bool bkeyEndsWithFirstWhitespace = pkey[1] == L'$';
    bool bHasTail = false;

    if (pkey[uiLength - 1] == L'\r' || bkeyEndsWithFirstWhitespace)
    {
        const size_t buffLen = uiLength + 1;
        MemoryManager::AutoScrapBuffer translateBuffA(buffLen * sizeof(wchar_t), 8);
        wchar_t* pscrapKey = static_cast<wchar_t*>(translateBuffA.pPtr);
        if (bkeyEndsWithFirstWhitespace)
        {
            pTail = pkey + 1;
            while (*pTail && !isspace(*pTail))
                ++pTail;
            wcscpy_s(pscrapKey, buffLen, pkey + 1);
            pscrapKey[pTail - (pkey + 1)] = 0;
            bHasTail = uiLength - kbuff.QLength() > 1;
        }
        else if (pkey[uiLength - 1] == L'\r')
        {
            wcscpy_s(pscrapKey, buffLen, pkey);
            pscrapKey[uiLength - 1] = 0;
        }
        if (bkeyEndsWithFirstWhitespace) kbuff << pscrapKey; else kbuff << pscrapKey;
    }
    else
    {
        kbuff << pkey;
    }

    BSFixedStringWCS translation;
    if (kbuff.QLength() > 1 && Translator.GetTranslation(translation, kbuff))
    {
        if (bHasTail)
        {
            const size_t suffixLen = uiLength - kbuff.QLength();
            const size_t uiSize = (size_t)translation.QLength() + 1 + suffixLen;
            MemoryManager::AutoScrapBuffer translateBuffB(uiSize * sizeof(wchar_t), 8);
            wchar_t* ptranslation = static_cast<wchar_t*>(translateBuffB.pPtr);
            wcscpy_s(ptranslation, uiSize, translation.QString());
            wcscat_s(ptranslation, uiSize, pTail);
            ptranslateInfo->SetResult(ptranslation);
        }
        else
        {
            ptranslateInfo->SetResult(translation.QString());
        }
    }
    else
    {
        ptranslateInfo->SetResult(pkey);
    }
}

// @f4 0x142b24340  bsmenu/BSScaleformTranslator.cpp:17
namespace ns_init_bWriteTranslationFile {
// src: PC_PDB_2019 0x142b24340: bWriteTranslationFile. One definition, two functions: its dynamic initializer 0x142b24340 and its atexit
// destructor 0x142c017d0.
SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);
}   // namespace ns_init_bWriteTranslationFile

// @f4 0x142c017d0
// src: PC_PDB_2019 0x142b24340: bWriteTranslationFile. One definition, two functions: its dynamic initializer 0x142b24340 and its atexit
// destructor 0x142c017d0.
SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);
