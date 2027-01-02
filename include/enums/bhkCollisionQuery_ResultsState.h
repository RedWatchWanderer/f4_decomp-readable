// bhkCollisionQuery::ResultsState
// src: PDB
#pragma once

namespace bhkCollisionQuery {
enum ResultsState
{
    RS_INVALID = 0,
    RS_READY = 1,
    RS_PENDING = 2,
    RS_EXPIRED = 3,
};
}
