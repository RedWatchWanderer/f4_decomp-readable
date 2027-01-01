// BGSProjectile::BGSProjectileFlags
// src: PC_PDB_2019
#pragma once

namespace BGSProjectile_BGSProjectileFlags
{
    enum BGSProjectileFlags
    {
        HITSCAN = 1,
        EXPLOSION,
        EXPLOSION_ALT_TRIGGER = 4,
        MUZZLE_FlASH = 8,
        BOUNCE_ON_IMPACT = 16,
        CAN_TURN_OFF = 32,
        CAN_PICKUP = 64,
        SUPERSONIC = 128,
        PINS_LIMBS = 256,
        PASS_SM_TRANSPARENT = 512,
        DISABLE_COMBAT_AIM_CORRECTION = 1024,
        PENETRATES_GEOMETRY = 2048,
        CONTINUOUS_UPDATE = 4096,
        SEEKS_TARGET = 8192,
        FIRST_MOTION_BIT = 16,
        MOTION_MISSILE = 0x10000,
        MOTION_GRENADE = 0x20000,
        MOTION_BEAM = 0x40000,
        MOTION_FLAMETHROWER = 0x80000,
        MOTION_CONE = 0x100000,
        MOTION_BARRIER = 0x200000,
        MOTION_ARROW = 0x400000,
        MOTIONTYPES = 0x7f0000,
    };
}
