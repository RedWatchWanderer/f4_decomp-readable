// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdlib.h>

// @f4 0x140cf6800
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSStringUtilities_Split_BGSSaveLoadManager {
// Source: disassembly of 0x140cf6800 (port of the twin 0x1412a5600 shape; Set body as in the twin's match) + PC_PDB_2019 facts: pdb_function name, params and locals (ptokContext, buff),
// pdb_class BSStringT<char,-1,DynamicMemoryManagementPol> layout; shared BSTArray.h / MemoryManager.h; map callee names.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1> (empty policy base)
template <class T, int N>
class DynamicMemoryManagementPol {
protected:
    uint64_t Allocate(uint64_t auiCount, T*& arpString);   // src: PC_PDB_2019 DynamicMemoryManagementPol::Allocate (map name, 0x140043110)
    // src: reasoned (the policy's release of a string block, the pair of PC_PDB_2019 DynamicMemoryManagementPol::Allocate)
    void Free(T* apString) { MemoryManager::Instance().Deallocate(apString, false); }
};

// @f4-second-body 0x140043110
// src: PC_PDB_2019 DynamicMemoryManagementPol::Allocate (body from the game's disassembly of 0x140043110)
template <class T, int N>
uint64_t DynamicMemoryManagementPol<T, N>::Allocate(uint64_t auiCount, T*& arpString)
{
    if (auiCount > (uint64_t)N)
        auiCount = (uint64_t)N;
    T* pString = static_cast<T*>(MemoryManager::Instance().Allocate(auiCount, 0, false));   // src: reasoned (the new block)
    arpString = pString;
    return pString ? auiCount : 0;
}

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol> (bscore/bsstring.h:459, 16 bytes)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    BSStringT(BSStringT&& arString) : sLen(arString.sLen)
    {
        unsigned short usMaxLen = arString.sMaxLen;   // src: reasoned (the taken max length); Q14: held so the source is cleared before the copy is stored, as the game's store order shows
        arString.sLen = 0;
        arString.sMaxLen = 0;
        sMaxLen = usMaxLen;
        T* pTaken = arString.pString;   // src: reasoned (the taken buffer); Q14: same store order
        arString.pString = 0;
        pString = pTaken;
    }
    ~BSStringT()
    {
        if (pString) {
            this->Free(pString);
            pString = 0;
        }
    }
    bool Set(const T* apString, uint64_t auiLength);

    T* pString;               // 0x00
    unsigned short sLen;      // 0x08
    unsigned short sMaxLen;   // 0x0a
};

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));   // src: reasoned (index of the new slot)
        new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(static_cast<T&&>(arItem));
        return uiIndex;
    }
    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStartIndex, uint32_t auiCount)
    {
        if (auiCount) {
            T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiStartIndex;   // src: reasoned (the item being destroyed)
            for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
                pItem->~T();
        }
    }
};

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>::Set (map name of 0x140044040), body from its disassembly
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Pol>
bool BSStringT<T, N, Pol>::Set(const T* apString, uint64_t auiLength)
{
    uint64_t uiLen = apString ? strlen(apString) : 0;   // src: reasoned (length of the new text)
    if (!auiLength)   // Q14: the length parameter reused as the wanted size, branch order as in the game
        auiLength = uiLen + 1;
    else
        ++auiLength;
    uint64_t uiSize = auiLength;   // src: reasoned (bytes wanted, the null included)
    T* pOldString = pString;   // src: reasoned (the buffer before a reallocation, freed after the copy)
    if (uiSize > sMaxLen) {
        uint64_t uiAllocated = this->Allocate(uiSize, pString);   // src: reasoned (bytes the policy gave back)
        sMaxLen = (unsigned short)(uiAllocated <= 0xffff ? uiAllocated : 0xffff);   // Q14: clamp written in the game's compare order
        if (sMaxLen < uiSize)
            uiSize = sMaxLen;
    }
    if (uiSize <= uiLen)
        uiLen = uiSize - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                uint64_t uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;   // src: reasoned (the size passed to the copy)
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                sLen = (unsigned short)(uiLen <= 0xffff ? uiLen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (uiSize) {
            *pString = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            this->Free(pOldString);
    }
    return uiLen != 0;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;   // src: reasoned (short name for the PDB string type)

extern "C" const char string_2[];

namespace BSStringUtilities {
template <class String, class Allocator>
void Split(const char* apString, const char* apSplitOn, BSTArray<String, Allocator>& arSplitStrings, bool abAllowEmptyFields);

// src: PC_PDB_2019 0x140cf6800
template <>
void Split<BSString, BSScrapArrayAllocator>(const char* apString, const char* apSplitOn, BSTArray<BSString, BSScrapArrayAllocator>& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t uiLen = (uint32_t)strlen(apString) + 1;   // src: reasoned (buffer length, null included)
    MemoryManager::AutoScrapBuffer buff(uiLen, 8);
    char* pBuffer = static_cast<char*>(buff.pPtr);   // src: reasoned (the scrap copy that strtok_s cuts up)
    strcpy_s(pBuffer, uiLen, apString);
    arSplitStrings.Clear(true);

    if (abAllowEmptyFields && uiLen > 1 && apSplitOn && *apString == *apSplitOn)
        arSplitStrings.Add(BSString(string_2));

    char* ptokContext = 0;
    for (char* pToken = strtok_s(pBuffer, apSplitOn, &ptokContext); pToken; pToken = strtok_s(0, apSplitOn, &ptokContext)) {   // src: reasoned (the current token)
        arSplitStrings.Add(BSString(pToken));
        if (abAllowEmptyFields) {
            for (; *ptokContext && strchr(apSplitOn, *ptokContext); ++ptokContext) {
                *ptokContext = 0;
                arSplitStrings.Add(BSString(ptokContext));
            }
        }
    }

    if (abAllowEmptyFields && uiLen > 1 && strchr(apSplitOn, apString[uiLen - 2]))
        arSplitStrings.Add(BSString(string_2));
}
}
}   // namespace ns_BSStringUtilities_Split_BGSSaveLoadManager
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cf97d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SavefileMetadata_FillDataFromFileName {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct _FILETIME
{
    uint32_t dwLowDateTime;
    uint32_t dwHighDateTime;
};

// src: PC_PDB_2019 (class layout)
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (class layout)
template <typename CharType, int MaxLength, typename MemoryPolicy>
class BSStringT : private MemoryPolicy
{
public:
    BSStringT()
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
    }

    BSStringT(const CharType* string, uint64_t length = 0)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(string, length);
    }

    BSStringT(const BSStringT& other)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(other.QString(), 0);
    }

    ~BSStringT()
    {
        CharType* p = pString;
        if (p)
        {
            MemoryManager::Instance().Deallocate(p, false);
            pString = 0;
        }
    }

    __declspec(noalias) bool Set(const CharType* string, uint64_t length);
    BSStringT& operator+=(const CharType* string);

    const CharType* QString() const { return pString ? pString : ""; }
    uint32_t QLength() const { return sLen == 0xffff ? static_cast<uint32_t>(strlen(pString)) : sLen; }
    void SetLength(uint64_t length) { sLen = static_cast<uint16_t>(length <= 0xffff ? length : 0xffff); }
    void SetChar(uint64_t index, const CharType& value)
    {
        if (pString && index < QLength())
        {
            pString[index] = value;
            if (value == 0)
                SetLength(index);
        }
    }

    CharType* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class layout)
template <typename ElementType, typename AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    ElementType& operator[](uint32_t index)
    {
        return static_cast<ElementType*>(AllocatorType::data)[index];
    }

    uint32_t QSize() const { return BSTArrayBase::size; }

    void InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(ElementType));
    }

    void Insert(uint32_t index, const ElementType& element)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        if (BSTArrayBase::InsertUninitialized(functor, AllocatorType::data, AllocatorType::QAllocSize(), index, sizeof(ElementType)))
            new (&operator[](index)) ElementType(element);
    }

    void RemoveLast()
    {
        operator[](QSize() - 1).~ElementType();
        --BSTArrayBase::size;
    }

    ~BSTArray()
    {
        ElementType* elements = static_cast<ElementType*>(AllocatorType::data);
        if (elements)
        {
            uint32_t count = QSize();
            for (uint32_t i = 0; i < count; ++i)
            {
                elements[i].~ElementType();
            }
            AllocatorType::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
};

typedef BSTArray<BSString, BSScrapArrayAllocator> BSScrapArray;

namespace BSStringUtilities
{
    template <typename StringType, typename AllocatorType>
    void Split(const char* string, const char* delimiters, BSTArray<StringType, AllocatorType>& array, bool allowEmpty);
}

bool BGSSaveLoadManager_IsSaveFileNameExitsave(const char* saveName);
uint64_t TranslateFileIDToPlayerID_char(const char* fileID);

extern uint32_t SurvivalSaveFlag_2;
extern uint32_t ModdedSaveFlag_2;

// src: PC_PDB_2019 (class layout)
struct SavefileMetadata
{
    char FileNameA[260];
    _FILETIME CreationTimestamp;
    uint64_t PlayerLevel;
    uint32_t FilenameVersion;
    uint32_t SaveGameNumber;
    uint64_t PlayerID;
    BSString PlayerName;
    BSString PlayerLocID;
    BSString PlayTime;
    bool IsValid;
    bool HasSaveNumber;
    bool NeedsSync;
    bool Modded;
    bool Survival;

    void FillDataFromFileName(const char* apSaveName);
};

// src: PC_PDB_2019 0x140cf97d0
void SavefileMetadata::FillDataFromFileName(const char* apSaveName)
{
    strcpy_s(FileNameA, sizeof(FileNameA), apSaveName);

    BSScrapArray stringA;
    stringA.InitialReserve(16);
    BSStringUtilities::Split(apSaveName, "_", stringA, true);

    IsValid = false;
    if (stringA.QSize() != 0)
    {
        FilenameVersion = static_cast<uint32_t>(_strtoui64(stringA[stringA.QSize() - 1].QString(), NULL, 10));
        switch (FilenameVersion)
        {
        case 1:
            IsValid = stringA.QSize() >= 8;
            break;
        case 2:
            IsValid = stringA.QSize() >= 7 && stringA.QSize() <= 8;
            break;
        default:
            IsValid = false;
            break;
        }
        stringA.RemoveLast();
    }

    if (IsValid)
    {
        HasSaveNumber = true;

        const char* saveName = stringA[0].QString();
        if (_strnicmp(saveName, "Autosave", 8) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 8, NULL, 10));
        else if (saveName && _strnicmp(saveName, "Save", 4) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 4, NULL, 10));
        else if (saveName && _strnicmp(saveName, "Quicksave", 9) == 0)
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 9, NULL, 10));
        else if (BGSSaveLoadManager_IsSaveFileNameExitsave(saveName))
            SaveGameNumber = static_cast<uint32_t>(_strtoui64(saveName + 8, NULL, 10));
        else
            IsValid = false;
    }

    if (IsValid)
    {
        PlayerID = TranslateFileIDToPlayerID_char(stringA[1].QString());
        if (stringA[1].QLength() > 8)
        {
            if ((PlayerID >> 32) & SurvivalSaveFlag_2)
                Survival = true;
            if ((PlayerID >> 32) & ModdedSaveFlag_2)
                Modded = true;
            BSString playername(stringA[1].QString() + ((Survival && Modded) ? 10u : 9u), 0);
            stringA.Insert(2, playername);
        }

        PlayerLevel = _strtoui64(stringA[stringA.QSize() - 1].QString(), NULL, 10);
        stringA.RemoveLast();

        if (stringA[stringA.QSize() - 1].QLength() == 14)
        {
            BSString workString(stringA[stringA.QSize() - 1].QString(), 4);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 4, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 6, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 8, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 10, 2);
            _strtoui64(workString.QString(), NULL, 10);
            workString.Set(stringA[stringA.QSize() - 1].QString() + 12, 2);
            _strtoui64(workString.QString(), NULL, 10);
        }
        stringA.RemoveLast();

        PlayTime.Set(stringA[stringA.QSize() - 1].QString(), 0);
        stringA.RemoveLast();

        PlayerLocID.Set(stringA[stringA.QSize() - 1].QString(), 0);
        stringA.RemoveLast();

        switch (FilenameVersion)
        {
        case 1:
        {
            PlayerName.Set(stringA[2].QString(), 0);
            for (uint32_t i = 3; i < stringA.QSize(); ++i)
            {
                PlayerName += "_";
                PlayerName += stringA[i].QString();
            }
            break;
        }
        case 2:
        {
            PlayerName.Set(stringA[2].QString(), 0);

            const char* encodedName = stringA[2].pString;
            uint64_t decodedLength = 0;
            if (encodedName && encodedName[0] != '\0')
            {
                char encodedByteString[3];
                while (encodedName[0] != '\0' && encodedName[1] != '\0')
                {
                    for (int64_t i = 0; i < 2; ++i)
                    {
                        char encodedChar = *encodedName++;
                        if ((encodedChar >= '0' && encodedChar <= '9') || (encodedChar >= 'A' && encodedChar <= 'F'))
                            encodedByteString[i] = encodedChar;
                        else
                        {
                            IsValid = false;
                            break;
                        }
                    }
                    if (!IsValid)
                        break;

                    encodedByteString[2] = '\0';
                    PlayerName.SetChar(decodedLength, static_cast<char>(_strtoui64(encodedByteString, NULL, 16)));
                    ++decodedLength;
                }
                if (decodedLength)
                    PlayerName.SetChar(decodedLength, '\0');
            }
            break;
        }
        default:
            IsValid = false;
            break;
        }
    }
}
}   // namespace ns_SavefileMetadata_FillDataFromFileName
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
