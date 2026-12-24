// Functions of shared/pathfinding/navmesh/NavMesh_LoadSave in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a649a0
namespace ns_init_bINIGlobalNavMeshCheck {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace ns_init_bINIGlobalNavMeshCheck

// @f4 0x142a64a00
namespace ns_init_bINIGlobalNavMeshCheckDeleteWarningTriangles {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace ns_init_bINIGlobalNavMeshCheckDeleteWarningTriangles

// @f4 0x142bbda30
namespace ns_atexit_bINIGlobalNavMeshCheck {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace ns_atexit_bINIGlobalNavMeshCheck

// @f4 0x142bbda70
namespace ns_atexit_bINIGlobalNavMeshCheckDeleteWarningTriangles {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace ns_atexit_bINIGlobalNavMeshCheckDeleteWarningTriangles
