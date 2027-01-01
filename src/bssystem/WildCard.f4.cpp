// Functions of bssystem/WildCard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141b46780  bssystem/WildCard.cpp:197
namespace ns_WildCard_MatchAll {
// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // Scratch memory released when the buffer goes out of scope.  src: PC_PDB_2019 (class name)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t alignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pPtr; }

        void* pPtr;
    };
};

// src: PC_PDB_2019 (namespace name)
namespace WildCard {
    bool MatchAny(const char* apString, const char* apPattern, unsigned int aFlags);
    bool MatchAll(const BSTArray<const char*, BSTArrayHeapAllocator>& arStringArray, const char* apPattern, unsigned int aFlags);
}

// Splits the pattern at '&' and requires every part to match at least one string.
// src: PC_PDB_2019 0x141b46780
bool WildCard::MatchAll(const BSTArray<const char*, BSTArrayHeapAllocator>& arStringArray, const char* apPattern, unsigned int aFlags)
{
    bool bnomatch = false;
    MemoryManager::AutoScrapBuffer buffer(strlen(apPattern) + 1, 8);
    char* pworkString = static_cast<char*>(buffer.GetPtr());
    pworkString[0] = '\0';
    unsigned int i = 0;

    while (apPattern && *apPattern && !bnomatch) {
        if (*apPattern == '&') {
            bool bMatch = false;
            for (unsigned int ii = 0; !bMatch && ii < arStringArray.GetSize(); ++ii) {
                bMatch = MatchAny(arStringArray[ii], pworkString, aFlags);
            }
            bnomatch = !bMatch;
            pworkString[0] = '\0';
            i = 0;
            ++apPattern;
        } else {
            pworkString[i++] = *apPattern;
            pworkString[i] = '\0';
            ++apPattern;
            if (!*apPattern) {
                bool bMatch = false;
                for (unsigned int ii = 0; !bMatch && ii < arStringArray.GetSize(); ++ii) {
                    bMatch = MatchAny(arStringArray[ii], pworkString, aFlags);
                }
                bnomatch = !bMatch;
            }
        }
    }
    return !bnomatch;
}
}   // namespace ns_WildCard_MatchAll

// @f4 0x141b46ab0  bssystem/WildCard.cpp:297
namespace ns_WildCard_Match {
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* pPtr; // Name inferred: the constructor stores the scrap heap allocation here.
    };
};

namespace WildCard {
void MakeString(char* dest, const char* source, size_t size, unsigned int flags);
int RecMatch(const char* string, const char* pattern, unsigned int flags);

// src: PC_PDB_2019 0x141b46ab0
bool Match(const char* apString, const char* apPattern, unsigned int aFlags)
{
    const size_t fileLen = strlen(apString) + 1;
    const size_t patternLen = strlen(apPattern) + 1;
    MemoryManager::AutoScrapBuffer buffer(fileLen + patternLen, 8);
    char* cpfile = static_cast<char*>(buffer.pPtr);
    char* cppat = cpfile + fileLen;
    MakeString(cpfile, apString, fileLen, aFlags);
    MakeString(cppat, apPattern, patternLen, aFlags);
    return RecMatch(cpfile, cppat, aFlags) == 1;
}
}
}   // namespace ns_WildCard_Match
