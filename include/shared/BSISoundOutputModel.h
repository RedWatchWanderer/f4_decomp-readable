#pragma once
#include "f4_common.h"

class BSISoundOutputModel {
public:
    virtual ~BSISoundOutputModel();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetUseDoppler() const;
    unsigned short GetStaticAttenuation() const;
};
