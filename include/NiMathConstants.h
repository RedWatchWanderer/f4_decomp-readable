// NiMathConstants.h: NI_INFINITY, the largest float, and FPERROR, the smallest difference that counts
// src: PC_PDB_2019 (names and types: const float NI_INFINITY in 747 of the original sources, FPERROR in 96; the value of FPERROR stands after PI in the game)
#pragma once
#include <float.h>

const float NI_INFINITY = FLT_MAX;
const float FPERROR = 0.0001f;
