#pragma once
#include "f4_common.h"

class ScrapHeap;

class BGSSaveLoadScrapBuffer
{
public:
    unsigned char* pBuffer;
    ScrapHeap* pScrapHeap;
    unsigned int uiAllocationSize;
};
