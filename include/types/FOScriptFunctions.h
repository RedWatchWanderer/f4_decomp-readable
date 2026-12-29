// FOScriptFunctions: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ConditionCheckParams;
struct FUNCTION_DATA;

class FOScriptFunctions
{
public:
    static bool GetParamIsTESForm(const FUNCTION_DATA &, unsigned int);
    static bool GetVATSValueConditionFunction(ConditionCheckParams &, void *, void *, float &);
};   // 0x1
