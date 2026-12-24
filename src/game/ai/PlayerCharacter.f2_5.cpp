// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140ec9100
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_lambda_09d1b657_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019
class TESObjectCELL
{
public:
    int GetDataX() const; // src: PC_PDB_2019 0x1403b1040
    int GetDataY() const; // src: PC_PDB_2019 0x1403b1060
};

struct CellCoord
{
    CellCoord(int aiX, int aiY) : x(aiX), y(aiY) {}

    int x;
    int y;
};

struct CellVisibilityFunctor;
int lambda_50357a28_operator_call(const CellVisibilityFunctor* apFunctor, TESObjectCELL* apCell);

// src: PC_PDB_2019 0x140ec9100
class lambda_09d1b6570448e4977e391e4cdb580d88
{
public:
    const CellCoord* pkCenterCell;
    const NiPoint3* pkPosition;
    const float* pfRadius;
    const CellVisibilityFunctor* pkVisitor;

    int operator()(TESObjectCELL* arCell) const;
};

// src: PC_PDB_2019 0x140ec9100
int lambda_09d1b6570448e4977e391e4cdb580d88::operator()(TESObjectCELL* arCell) const
{
    const CellCoord kCellCoord(arCell->GetDataX(), arCell->GetDataY());
    const NiPoint3 kClosestPoint(
        (kCellCoord.x > pkCenterCell->x) ? static_cast<float>(kCellCoord.x << 12)
            : ((kCellCoord.x < pkCenterCell->x) ? static_cast<float>((kCellCoord.x + 1) << 12) : pkPosition->x),
        (kCellCoord.y > pkCenterCell->y) ? static_cast<float>(kCellCoord.y << 12)
            : ((kCellCoord.y < pkCenterCell->y) ? static_cast<float>((kCellCoord.y + 1) << 12) : pkPosition->y),
        pkPosition->z);

    if ((kClosestPoint - *pkPosition).SqrXYLength() <= *pfRadius * *pfRadius)
        return lambda_50357a28_operator_call(pkVisitor, arCell);

    return 1;
}
}   // namespace ns_lambda_09d1b657_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
