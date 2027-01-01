#include "f4_common.h"
#include "MemoryManager.h"
#include "types/ScrapHeap.h"
#include "types/BSLog.h"



int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);   // src: PC_PDB_2019 0x1400431d0

extern unsigned __int64 BSTimer_uiFrequency;   // the performance counter rate BSTimer::Init stores (QueryPerformanceFrequency)

class BSTimer
{
protected:
    __int64 GetHighPrecisionTime() const;   // src: PC_PDB_2019 0x141b1a1a0
    __int64 iStartTime;   // 0x0: the counter value at the last start

public:
    unsigned __int64 GetElapsedMicroSeconds() const;
};

// Inline in the timer's header: every caller inlines it, and a unit that uses it still carries the unreferenced
// out-of-line copy (0x141347cf0).
inline unsigned __int64 BSTimer::GetElapsedMicroSeconds() const
{
    return (GetHighPrecisionTime() - iStartTime) * 1000000 / BSTimer_uiFrequency;
}

class BGSGameScriptProfiler
{
public:
    char unk00[0xc0];   // 0x0: not modelled yet
    BSTimer kTimer;     // 0xc0
};

// The logging lambda of BGSGameScriptProfiler.cpp: the entry's text buffer and its name by reference, the profiler
// (the enclosing member function's this) by value.
struct lambda_4b4d6ab8f48daf73c60a8fa799f8cb94
{
    char*& slogLine;
    const char*& ptagString;
    BGSGameScriptProfiler* __this;

    void operator()(BSLog& arLog) const;
};

// src: PC_PDB_2019 0x141344b90
void lambda_4b4d6ab8f48daf73c60a8fa799f8cb94::operator()(BSLog& arLog) const
{
    if (!slogLine)
    {
        const unsigned int uiSize = static_cast<unsigned int>(strlen(ptagString)) + 22;
        slogLine = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize, 8));
        FormatTextBuffer(slogLine, uiSize, "%I64u^%s", __this->kTimer.GetElapsedMicroSeconds(), ptagString);
    }
    arLog.WriteEntry(slogLine, false);
}
