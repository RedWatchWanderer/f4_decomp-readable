// BSISoundCategoryUtils::FadeType
// src: PDB
#pragma once

namespace BSISoundCategoryUtils {
enum FadeType
{
    ExclusiveAtten = 0,
    ExclusivePauseUnpause = 1,
    ExclusiveMuteUnmute = 2,
    BranchAtten = 3,
    BranchPauseUnpause = 4,
    BranchMuteUnmute = 5,
    EnumCount = 6,
};
}
