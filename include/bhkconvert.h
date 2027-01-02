// bhkconvert.h: conversion between the game's units of length and those of the physics library Havok (bshavok/bhkconvert.h).
// Every source file that includes this header has its own copy of the constants, and start-up functions that compute those which are made
// from other constants. They only appear when an object with a constructor stands before them in the file; else the compiler knows the values.
// src: PDB 1.10.155 (names, types and namespace); the values are those of the game's data. That fHk2BSScaleSC is made from fHkScaleSC is
// reasoned: it lies with the computed constants, not with the plain ones.
#pragma once
#include "f4_common.h"
#include <xmmintrin.h>

namespace bhkConvert
{
const float fHkScaleSC = 1.0f;
const float fHk2BSScaleSC = 69.99125f * fHkScaleSC;      // one unit of Havok in units of the game
const float fBS2HkScaleSC = 1.0f / fHk2BSScaleSC;
const __m128 vHk2BSScaleSC = { fHk2BSScaleSC, fHk2BSScaleSC, fHk2BSScaleSC, 0.0f };
const __m128 vBS2HkScaleSC = { fBS2HkScaleSC, fBS2HkScaleSC, fBS2HkScaleSC, 0.0f };
}
