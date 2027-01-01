#include "shared/bnet_library.h"
#include <stdlib.h>

// src: PC_PDB_2019 0x1425b0570
bnet::BNet::ErrorCode bnet::BNet::Initialize(const Product& arProduct, Language aLanguage, const char* apUrl, unsigned short ausPort)
{
    return Initialize(arProduct, aLanguage, ServerInfo(apUrl, ausPort), Allocator(&malloc, &free), EmptyTerminationCB(), nullptr, nullptr,
        &DefaultAssertHandler, BNetOption::DEFAULT_JOB_THREAD_COUNT, false);
}
