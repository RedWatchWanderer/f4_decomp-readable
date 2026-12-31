// hkMeshSystem: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkClass;
struct hkIndexedTransformSetCinfo;
class hkMatrix4f;
class hkMeshBody;
class hkMeshMaterial;
struct hkMeshSectionCinfo;
class hkMeshShape;
class hkMeshTexture;
class hkMeshVertexBuffer;
struct hkQTransform;
struct hkVertexFormat;

class hkMeshSystem
{
public:
    virtual ~hkMeshSystem();
    virtual void __first_virtual_table_function__();
    virtual const hkClass *getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int *getMaterialRegistry() const;
    virtual hkMeshShape *createShape(const hkMeshSectionCinfo *, int);
    virtual hkMeshShape *createCompoundShape(const int *, const hkMatrix4f *, int);
    virtual hkMeshShape *createCompoundShape(const int *, const hkQTransform *, int);
    virtual hkMeshBody *createBody(const hkMeshShape *, const hkMatrix4f &, hkIndexedTransformSetCinfo *);
    virtual hkMeshVertexBuffer *createVertexBuffer(const hkVertexFormat &, int);
    virtual hkMeshVertexBuffer *createVertexBuffer(const hkMeshVertexBuffer *, int);
    virtual void findSuitableVertexFormat(const hkVertexFormat &, hkVertexFormat &);
    virtual hkMeshMaterial *createMaterial();
    virtual hkMeshMaterial *cloneMaterial(const hkMeshMaterial *);
    virtual hkMeshTexture *createTexture();
    virtual void addBody(hkMeshBody *);
    virtual void removeBody(hkMeshBody *);
    virtual void update();
    virtual void freeResources();
};
