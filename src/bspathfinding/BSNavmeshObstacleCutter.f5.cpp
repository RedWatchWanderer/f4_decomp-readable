// Functions of bspathfinding/BSNavmeshObstacleCutter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b402d0
namespace ns_init_fMaxHeightFromNavmeshToObstacleBoxBottomC {
// src: PC_PDB_2019 0x142b402d0: fMaxHeightFromNavmeshToObstacleBoxBottomC. One definition, two functions: its dynamic initializer 0x142b402d0 and its atexit
// destructor 0x142c03f80.
SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
}   // namespace ns_init_fMaxHeightFromNavmeshToObstacleBoxBottomC

// @f4 0x142b40340
namespace ns_init_fMaxHeightFromObstacleBoxTopToNavmeshC {
// src: PC_PDB_2019 0x142b40340: fMaxHeightFromObstacleBoxTopToNavmeshC. One definition, two functions: its dynamic initializer 0x142b40340 and its atexit
// destructor 0x142c03fc0.
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);
}   // namespace ns_init_fMaxHeightFromObstacleBoxTopToNavmeshC
