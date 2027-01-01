// HitData::Flag
// src: PC_PDB_2019
#pragma once

namespace HitData_Flag
{
    enum Flag
    {
        HD_BLOCKED = 1,
        HD_BLOCK_WITH_WEAPON,
        HD_BLOCK_CANDIDATE = 4,
        HD_CRITICAL = 8,
        HD_CRITICAL_ON_DEATH = 16,
        HD_FATAL = 32,
        HD_DISMEMBER_LIMB = 64,
        HD_EXPLODE_LIMB = 128,
        HD_CRIPPLE_LIMB = 256,
        HD_DISARM = 512,
        HD_DISABLE_WEAPON = 1024,
        HD_SNEAK_ATTACK = 2048,
        HD_IGNORE_CRITICAL = 4096,
        HD_PREDICT_DAMAGE = 8192,
        HD_PREDICT_BASE_DAMAGE = 16384,
        HD_BASH = 32768,
        HD_TIMED_BASH = 0x10000,
        HD_POWER_ATTACK = 0x20000,
        HD_MELEE_ATTACK = 0x40000,
        HD_RICOCHET = 0x80000,
        HD_EXPLOSION = 0x100000,
    };
}
