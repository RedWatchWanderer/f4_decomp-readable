#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <vector>
#include "NewOverloads.h"


// src: PC_PDB_2019 (class name)
template <class T>
class FR2MatrixVTC {
public:
    ~FR2MatrixVTC();

    T* pData;
    uint64_t uiRows;
    uint64_t uiCols;
    uint64_t uiCapacity;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: a header word, then four residual matrices.
struct FanFgResidualS {
    uint64_t uiHeader;
    FR2MatrixVTC<float> kResiduals[4];
};

// src: PC_PDB_2019 0x142933570
template void std::vector<FanFgResidualS>::_Reallocate(size_t);
