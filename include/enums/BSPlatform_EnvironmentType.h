// BSPlatform::EnvironmentType
// src: PDB
#pragma once

namespace BSPlatform {
enum EnvironmentType
{
    Unknown = 0,
    Development = 1,
    Testing = 2,
    Integration = 3,
    LoadTest = 4,
    Staging = 5,
    Cert = 6,
    Production = 7,
    Count = 8,
};
}
