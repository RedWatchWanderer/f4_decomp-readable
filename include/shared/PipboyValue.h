#pragma once
#include "f4_common.h"

struct PipboyValue {
    // src: PC_PDB_2019
    enum SERIALIZATION_DATA_TYPE : unsigned char
    {
        SDT_BOOL,
        SDT_INT_8,
        SDT_UINT_8,
        SDT_INT_32,
        SDT_UINT_32,
        SDT_FLOAT,
        SDT_STRING,
        SDT_ARRAY,
        SDT_OBJECT,
    };

  void *methods;
  char valueState[16];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetId() const;
    void ClearDirtyToCompanion();
    void SetDirty();
    void SetDirtyToGame();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDirtyToCompanion();
};
