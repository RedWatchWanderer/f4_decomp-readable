// BSResource::ResourceState
// src: PDB 1.10.155
#pragma once

namespace BSResource {
enum ResourceState
{
    RS_NON_EXISTENT = 0,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000,
    RS_DATA_LOCKED = 0x80000000,
    RS_REQUEST_COUNT_MASK = 0x07ffffff,
};
}
