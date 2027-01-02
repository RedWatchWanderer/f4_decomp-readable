// Functions of shared/pathfinding/obstacle/NavMeshObstacleTask in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include <intrin.h>
#include "types/BSNavmeshObstacleData.h"

// @f4 0x140766a10  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:238
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS


class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    unsigned int GetUndoDataIndexForObstacle(const NiPointer<BSNavmeshObstacleData>& arObstacle);
    volatile long uiRefCount; // 0x8
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObj)
    {
        if (apObj)
            _InterlockedIncrement(&apObj->uiRefCount);
        return apObj;
    }
    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(&apObj->uiRefCount) == 0)
            delete apObj;
    }
};

template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObj) : pPtr(apObj) { RefCount<T>::Acquire(apObj); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCount<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

enum OBSTACLE_TASK_TYPE
{
    OBSTACLE_TASK_TYPE_ADD_OBSTACLE = 0x10,
    OBSTACLE_TASK_TYPE_ADD_OBSTACLE_FOR_UPDATE = 0x11,
    OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE = 0x20,
    OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE_FOR_UPDATE = 0x21,
    OBSTACLE_TASK_TYPE_ADD_DOOR = 0x30,
    OBSTACLE_TASK_TYPE_REMOVE_DOOR = 0x40,
};

enum OBSTACLE_TASK_RESULT
{
    OBSTACLE_TASK_RESULT_SUCCESS = 0
};

class ObstacleTaskNavMeshOperation
{
public:
    NiPointer<BSNavmeshObstacleData> spObstacle; // 0x0
    OBSTACLE_TASK_TYPE eType;                    // 0x8
    OBSTACLE_TASK_RESULT eResult;                // 0xc
    BSTSmartPointer<BSNavmesh> spNavMesh;        // 0x10
};

class ObstacleTaskData
{
public:
    static int SortOperationsFunction(const ObstacleTaskNavMeshOperation& apOp1, const ObstacleTaskNavMeshOperation& apOp2);
};

int ObstacleTaskData::SortOperationsFunction(const ObstacleTaskNavMeshOperation& apOp1, const ObstacleTaskNavMeshOperation& apOp2)
{
    int iRetVal = 0;
    switch (apOp1.eType)
    {
    case OBSTACLE_TASK_TYPE_REMOVE_DOOR:
        iRetVal = (apOp2.eType == OBSTACLE_TASK_TYPE_REMOVE_DOOR) ? 0 : -1;
        break;
    case OBSTACLE_TASK_TYPE_ADD_DOOR:
        iRetVal = (apOp2.eType == OBSTACLE_TASK_TYPE_ADD_DOOR) ? 0 : 1;
        break;
    case OBSTACLE_TASK_TYPE_ADD_OBSTACLE:
    case OBSTACLE_TASK_TYPE_ADD_OBSTACLE_FOR_UPDATE:
        switch (apOp2.eType)
        {
        case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE:
        case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE_FOR_UPDATE:
            iRetVal = 1;
            break;
        case OBSTACLE_TASK_TYPE_REMOVE_DOOR:
            iRetVal = 1;
            break;
        case OBSTACLE_TASK_TYPE_ADD_DOOR:
            iRetVal = -1;
            break;
        case OBSTACLE_TASK_TYPE_ADD_OBSTACLE:
        case OBSTACLE_TASK_TYPE_ADD_OBSTACLE_FOR_UPDATE:
            iRetVal = apOp1.spObstacle->SourceFormID - apOp2.spObstacle->SourceFormID;
            break;
        default:
            break;
        }
        break;
    case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE:
    case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE_FOR_UPDATE:
        switch (apOp2.eType)
        {
        case OBSTACLE_TASK_TYPE_ADD_OBSTACLE:
        case OBSTACLE_TASK_TYPE_ADD_OBSTACLE_FOR_UPDATE:
            iRetVal = -1;
            break;
        case OBSTACLE_TASK_TYPE_ADD_DOOR:
            iRetVal = -1;
            break;
        case OBSTACLE_TASK_TYPE_REMOVE_DOOR:
            iRetVal = 1;
            break;
        case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE:
        case OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE_FOR_UPDATE:
            {
                BSTSmartPointer<BSNavmesh> spMesh = apOp1.spNavMesh;
                if (spMesh)
                {
                    unsigned int uiIndex1 = spMesh->GetUndoDataIndexForObstacle(apOp1.spObstacle);
                    unsigned int iindex2 = spMesh->GetUndoDataIndexForObstacle(apOp2.spObstacle);
                    iRetVal = iindex2 - uiIndex1;
                }
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

    if (iRetVal == 0)
    {
        NiPoint3A kExtents1 = apOp1.spObstacle->BoxMax - apOp1.spObstacle->BoxMin;
        NiPoint3A kExtents2 = apOp2.spObstacle->BoxMax - apOp2.spObstacle->BoxMin;
        float fvolume1 = kExtents1.x * kExtents1.y * kExtents1.z;
        float fvolume2 = kExtents2.y * kExtents2.x * kExtents2.z;

        if (fvolume1 < fvolume2)
            iRetVal = 1;
        else if (fvolume1 > fvolume2)
            iRetVal = -1;
        else
            iRetVal = 0;

        if (apOp1.eType == OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE || apOp1.eType == OBSTACLE_TASK_TYPE_REMOVE_OBSTACLE_FOR_UPDATE)
            iRetVal = -iRetVal;
    }
    return iRetVal;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
