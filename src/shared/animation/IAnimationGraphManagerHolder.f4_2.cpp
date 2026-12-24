// Functions of shared/animation/IAnimationGraphManagerHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkcdRay.h"
#include <intrin.h>

// @f4 0x14081ce00
namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphProjectName {
typedef uint64_t vfunc_t(...);

class BSFixedString;
class IAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder {
public:
    void GetAnimationGraphProjectName(BSFixedString & arProjectName) const;
};

extern __declspec(thread) uint32_t etMemContextS_2;
void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_GetNameFunctor(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
inline void decref_14(uint8_t * v1, uint8_t * home_8)
{
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)home_8))(home_8,1);
    }
}

// src: PC_PDB_2019 0x14081ce00
void IAnimationGraphManagerHolder::GetAnimationGraphProjectName(BSFixedString & arProjectName) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arProjectName;
    uint8_t *v1;
    char v3;
    uint8_t *home_8;
    uint8_t *home_10;

    home_8 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x73);
    home_10 = a1;
    v3 = (*(char (**)(uint8_t *, uint8_t * *))(*(int64_t *)self + 0x20))(self,&home_8);
    if (v3 != '\0') {
        BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_GetNameFunctor (home_8,(uint8_t *)&home_10);
    }
    if (home_8 != (uint8_t *)0x0) {
        v1 = home_8 + 8;
        decref_14(v1, home_8);
    }
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphProjectName

// @f4 0x14081cf50
namespace ns_IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer() : object(0) {}
    ~SmartPointer() {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    T* object;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

void BSAnimationGraphManager_Update(RefCounted* package, TESForm* form);

class PackageBuilder {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Begin(SmartPointer<RefCounted>* package);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual bool IsReady();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Prepare(SmartPointer<RefCounted>* package);
    virtual void Finish(SmartPointer<RefCounted>* package);

    bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(TESForm* form);
};

// Builds a package for form.
bool PackageBuilder::IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(TESForm* form) {
    bool result = false;
    SmartPointer<RefCounted> package;
    if ((form->formType != 0 || IsReady()) && Begin(&package)) {
        Prepare(&package);
        BSAnimationGraphManager_Update(package.object, form);
        Finish(&package);
        result = true;
    }
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData
