// BSFaceGenAnimationUtils::UpdateFromLipResult
// src: PC_PDB_2019
#pragma once

namespace BSFaceGenAnimationUtils
{
    enum UpdateFromLipResult
    {
        ChannelsChanged,
        ChannelsUnchanged,
        LipFileNotAvailable = -1,
    };
}
