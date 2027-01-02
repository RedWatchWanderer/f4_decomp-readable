// IHandlerFunctor.h: IHandlerFunctor<ObjectType, DataType>, the base of the objects that handle one named animation event of an object.
// One definition for all its types.
// src: PC_PDB_2019 (the type records: base, members, methods and their parameters)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

template<class ObjectType, class DataType> class IHandlerFunctor : public BSIntrusiveRefCounted
{
public:
    IHandlerFunctor() {}
    IHandlerFunctor(const IHandlerFunctor&);
    virtual ~IHandlerFunctor() {}
    bool operator()(ObjectType& arObject, const DataType& arData);
    virtual bool executeHandler(ObjectType& arObject, const DataType& arData) = 0;
    IHandlerFunctor& operator=(IHandlerFunctor&);
};
