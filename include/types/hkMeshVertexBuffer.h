// hkMeshVertexBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkVertexFormat;

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum LockResult
    {
        RESULT_FAILURE,
        RESULT_SUCCESS,
        RESULT_IN_USE,
    };

    virtual ~hkMeshVertexBuffer();
    virtual hkMeshVertexBuffer *clone();
    virtual bool isSharable();
    virtual void getVertexFormat(hkVertexFormat &);
    virtual int getNumVertices();
    virtual int lock(void *, void *);   // const hkMeshVertexBuffer::LockInput &; hkMeshVertexBuffer::LockedVertices &
    virtual int partialLock(void *, void *, void *);   // const hkMeshVertexBuffer::LockInput &; const hkMeshVertexBuffer::PartialLockInput &; hkMeshVertexBuffer::LockedVertices &
    virtual void getElementVectorArray(void *, int, float *);   // const hkMeshVertexBuffer::LockedVertices &
    virtual void setElementVectorArray(void *, int, const float *);   // const hkMeshVertexBuffer::LockedVertices &
    virtual void getElementIntArray(void *, int, int *);   // const hkMeshVertexBuffer::LockedVertices &
    virtual void setElementIntArray(void *, int, const int *);   // const hkMeshVertexBuffer::LockedVertices &
    virtual void unlock(void *);   // const hkMeshVertexBuffer::LockedVertices &
};   // 0x10
