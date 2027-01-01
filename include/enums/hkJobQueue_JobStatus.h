// hkJobQueue::JobStatus
// src: PC_PDB_2019
#pragma once

namespace hkJobQueue_JobStatus
{
    enum JobStatus
    {
        JOB_INVALID = -1,
        GOT_NEXT_JOB,
        NO_JOBS_AVAILABLE,
        ALL_JOBS_FINISHED,
        JOBS_AVAILABLE_BUT_NOT_FOR_CURRENT_ELF,
        SPU_QUIT_ELF,
    };
}
