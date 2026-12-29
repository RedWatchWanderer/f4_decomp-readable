// BSFaceGenModelMeshData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"

class BSFaceGenMorphData;
class BSTriShape;
class NiNode;

class BSFaceGenModelMeshData : public BSIntrusiveRefCounted
{
public:
    NiPointer<NiNode> spModelRoot;   // 0x8
    NiPointer<BSTriShape> spModel;   // 0x10
    __declspec(align(8)) uint8_t hTri[0x8];   // BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSma, 0x18
    NiPointer<BSFaceGenMorphData> spCharGenMorphs;   // 0x20
};   // 0x28
