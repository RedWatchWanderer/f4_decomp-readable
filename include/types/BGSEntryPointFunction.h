// BGSEntryPointFunction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectREFR;

class BGSEntryPointFunction
{
public:
    static void AddActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void MultiplyActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void MultiplyOnePlusActorValueMultFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AddLeveledListToTargetFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void AddActivateChoiceFunction(TESObjectREFR *, int, unsigned char, void **, void *);
    static void SetBooleanGraphVariableFunction(TESObjectREFR *, int, unsigned char, void **, void *);
};   // 0x1
