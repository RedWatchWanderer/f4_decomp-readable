// hknpWorld: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;

class hknpWorld
{
public:
    // src: PC_PDB_2019
    enum UpdateMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES,
        UPDATE_MASS_PROPERTIES,
        KEEP_MASS_PROPERTIES,
    };

    // src: PC_PDB_2019
    enum SimulationStage
    {
        SIMULATION_DONE = 1,
        SIMULATION_PRE_COLLIDE,
        SIMULATION_COLLIDE = 4,
        SIMULATION_POST_COLLIDE = 8,
        SIMULATION_PRE_SOLVE = 16,
        SIMULATION_SOLVE = 32,
        SIMULATION_POST_SOLVE = 64,
    };

    // src: PC_PDB_2019
    enum RebuildMassPropertiesMode
    {
        REBUILD_NOW,
        REBUILD_DELAYED,
    };

    // src: PC_PDB_2019
    enum RebuildCachesMode
    {
        REBUILD_COLLISION_CACHES,
        KEEP_COLLISION_CACHES,
    };

    // src: PC_PDB_2019
    enum PivotLocation
    {
        PIVOT_BODY_POSITION,
        PIVOT_CENTER_OF_MASS,
    };

    // src: PC_PDB_2019
    enum AdditionMode
    {
        DO_NOT_ADD_BODY,
        ADD_BODY_NOW,
        ADD_BODY_IN_NEXT_STEP,
    };

    virtual ~hknpWorld();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
};
