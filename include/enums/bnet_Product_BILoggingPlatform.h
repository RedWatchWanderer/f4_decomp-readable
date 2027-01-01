// bnet::Product::BILoggingPlatform
// src: PC_PDB_2019
#pragma once

namespace bnet
{
    namespace Product_BILoggingPlatform
    {
        enum BILoggingPlatform
        {
            INVALID_PLATFORM,
            Windows,
            MacOS,
            AppleAppStore,
            GooglePlayStore,
            MicrosoftStore = 7,
            Playstation,
            Web,
            Steam,
            AmazonAppStore,
            GOG,
            Nintendo,
            NoLauncher,
            Server,
            Twitch,
            Xbox,
        };
    }
}
