// bnet::UgcType::Sort
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace UgcType
    {
        enum Sort
        {
            Unordered,
            MostPopularAllTime,
            MostPopularDay,
            MostPopularWeek,
            MostPopularMonth,
            MostDownloadedAllTime,
            MostFollowedAllTime,
            MostFollowedDay,
            MostFollowedWeek,
            MostFollowedMonth,
            HighestRatedAllTime,
            HighestRatedDay,
            HighestRatedWeek,
            HighestRatedMonth,
            DatePublished,
            DateUpdated,
            Alphabetical,
        };
    }
}
