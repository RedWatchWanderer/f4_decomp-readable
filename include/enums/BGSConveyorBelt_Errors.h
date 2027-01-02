// BGSConveyorBelt::Errors
// src: PDB
#pragma once

namespace BGSConveyorBelt {
enum Errors : unsigned int
{
    ERR_OK = 0,
    ERR_NO_3D = 1,
    ERR_BAD_TARGET = 2,
    ERR_NO_WORLD = 3,
    ERR_ALREADY_ADDED = 4,
    ERR_NOT_FOUND = 5,
};
}
