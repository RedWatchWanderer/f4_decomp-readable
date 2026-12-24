#pragma once
#include "f4_common.h"

// BGSObjectInstance // src: PDB 1.10.155
struct BGSObjectInstance
{
	void* pObject;
	void* spInstanceData; // BSTSmartPointer<TBO_InstanceData>, just the raw pointer
};
