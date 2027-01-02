// BGSMod::Filter::OP
// src: PDB
#pragma once

namespace BGSMod {
namespace Filter {
enum OP
{
    OP_FLOAT = 0,
    OP_INT = 1,
    OP_STRING = 2,
    OP_PAIRS = 3,
    OP_PROPERTY = 4,
    OP_PROPERTYI = 5,
    OP_NAME = 32,
    OP_LEVEL = 33,
    OP_MOD = 34,
    OP_AND = 64,
    OP_OR = 65,
    OP_NOT = 66,
    OP_SPAREN = 67,
    OP_EPAREN = 68,
    OP_EQ = 128,
    OP_NE = 129,
    OP_LT = 130,
    OP_LE = 131,
    OP_GT = 132,
    OP_GE = 133,
    OP_WITHIN = 134,
    OP_NONE = 255,
};
}
}
