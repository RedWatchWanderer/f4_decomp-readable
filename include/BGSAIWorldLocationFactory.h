// BGSAIWorldLocationFactory.h: BGSAIWorldLocationFactory, the factories of the IAIWorldLocation classes by their names.
// src: PC_PDB_2019 (the type record: base, method and its parameter)
#pragma once
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"

class IAIWorldLocation;

class BGSAIWorldLocationFactory : public BSTCreateFactoryManager<BSFixedString, IAIWorldLocation, 16>
{
public:
    static void DestroySafe(const IAIWorldLocation*);
};
