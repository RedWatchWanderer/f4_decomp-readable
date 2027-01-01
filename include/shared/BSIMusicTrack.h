#pragma once
#include "f4_common.h"

class BSIMusicTrack {
public:
    // src: PC_PDB_2019
    enum MUSIC_STATUS
    {
        MS_INACTIVE,
        MS_PLAYING,
        MS_PAUSED,
        MS_FINISHING,
        MS_FINISHED,
    };

    virtual ~BSIMusicTrack();
};
