#pragma once
#include "f4_common.h"

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void *);   // const Scaleform::GFx::FunctionHandler::Params &
    virtual void MapCodeObjectFunctions();
    uint8_t pad08[8];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MapCodeMethodToASFunction(const char *, int);
};
