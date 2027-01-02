// BSContainer::ForEachResult
// src: PDB
#pragma once

namespace BSContainer {
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2,
};
}
