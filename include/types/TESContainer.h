// TESContainer: class, form component: the objects that a container or an actor starts with
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "enums/BSContainer.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"

template<class T0> class BSScrapArray;
class BaseFormComponent;
struct CONTAINER_OBJECT_FILE;
class ContainerItemExtra;
class ContainerObject;
class TESForm;
class TESObject;

class TESContainer : public BaseFormComponent
{
public:
    // virtual functions of this class in vftable order
    virtual ~TESContainer();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *);
    TESContainer();
    void FreeObjectList();
    ContainerObject *AddObject(CONTAINER_OBJECT_FILE *);
    ContainerObject *AddObject(TESObject *, int, ContainerItemExtra *);
    void AddDuplicateObject(ContainerObject *);
    ContainerObject *GetFirstContainerObject();
    void RemoveContainerObject(ContainerObject *);
    void ReplaceObject(TESObject *, TESObject *);
    bool HasObject(unsigned int) const;
    bool HasObject(TESObject *) const;
    bool IsEmpty() const;
    float GetContainerWeight() const;
    int GetObjectCount(const TESObject *) const;
    char Compare(ContainerObject *, ContainerObject *);
    static bool ContainerCanHoldType(ENUM_FORM_ID);
    static bool ContainerCanHoldForm(const TESForm *);
    static bool IsGold(const TESObject *);
    void GetFilteredObjects(BSScrapArray<ContainerObject *> &) const;
    unsigned int QNumContainerObjects() const;
    ContainerObject **QContainerObjectsA(unsigned int &);
    void AllocateNewContainerArray(unsigned int);
protected:
    void AddToHead(ContainerObject *);
public:
    template <class F> BSContainer::ForEachResult ForEachContainerObject(const F &) const;
public:
    static const unsigned int uiComponentType;
    ContainerObject **pContainerObjectsA;   // 0x8
    unsigned int uiNumContainerObjects;   // 0x10
};   // 0x18
