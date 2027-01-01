// BSXAudio2DataSrc::AsyncOpenState
// src: PC_PDB_2019
#pragma once

namespace BSXAudio2DataSrc_AsyncOpenState
{
    enum AsyncOpenState
    {
        AOS_NONE,
        AOS_READING_HEAD,
        AOS_READING_TAIL,
        AOS_FINISHED,
        AOS_COUNT,
    };
}
