// BSSubGraphDataTypes.h: the identifier that stands for no animation subgraph (bsanimation/BSSubGraphDataTypes.h).
// Every source file that includes this header has its own copy and a start-up function that constructs it.
// It needs #define SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS before the first #include (the constructor).
// src: PDB 1.10.155 (names, type and namespace)
#pragma once
#include "shared/SubgraphIdentifier.h"

namespace SubgraphDataUtils
{
const SubgraphIdentifier EmptyIdentifierSC(0);
}
