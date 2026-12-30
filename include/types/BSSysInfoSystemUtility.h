// BSSysInfoSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSysInfoSystemUtility
{
public:
    virtual ~BSSysInfoSystemUtility();
    virtual void DoInitialize();
    virtual void DoDestroy();
    static BSSysInfoSystemUtility &QInstance();
    static int GetLanguage(const char *);
    static int GetEFIGSLanguage(const int);

    int eLanguage;   // 0x8
    unsigned int uiGamepadButtonAssignment[16];   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Initialize();
    void Destroy();
};   // 0x50
