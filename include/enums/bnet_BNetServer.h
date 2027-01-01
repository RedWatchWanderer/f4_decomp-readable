// bnet::BNetServer
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    enum BNetServer
    {
        Main,
        Beam,
        Session,
        Presence,
        Entitlements,
        Cdp,
        Ugc,
        Notification_REST,
        Notification,
        Friends,
        VCCS,
        OAuth,
        TitleStorage,
        Services,
        EventLogging,
        CMS,
        ProfanityFilter,
        CloudSave,
        Gsp,
        CDS,
        Count,
        WebPurify = 16,
    };
}
