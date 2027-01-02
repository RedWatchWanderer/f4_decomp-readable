// Functions of game/ai/animation/BGShkMatFadeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "shared/BShkNonTransformController.h"
#include "shared/BSTDerivedCreator.h"

// @f4 0x140f9a7c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGShkMatFadeController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BSFixedString;

class BShkNonTransformController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBGShkMatFadeController@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
struct AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGShkMatFadeController

// @f4 0x140f9a810
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGShkMatFadeController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BSFixedString;

class BShkNonTransformController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGShkMatFadeController

// @f4 0x140f9a860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGShkMatFadeController {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BShkNonTransformController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGShkMatFadeController

// @f4 0x140f9a8b0
namespace ns_BGShkMatFadeController_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BGShkMatFadeController
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* spTarget;
};
extern void* BShkNonTransformController_vftable[];

BGShkMatFadeController* BGShkMatFadeController_scalar_deleting_dtor(BGShkMatFadeController* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BShkNonTransformController_vftable;
	if (NiRefObject* p10 = apThis->spTarget)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGShkMatFadeController_scalar_deleting_dtor

// @f4 0x140f9a920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BGShkMatFadeController {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: reasoned (stand-in layouts)
class NiRefObject;
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    uint32_t uiSource;
    NiRefObject* spTarget;
    BShkNonTransformController() : uiSource(0), spTarget(0) {}
};

class BGShkMatFadeController : public BShkNonTransformController {
public:
    float fLastFade;
    BGShkMatFadeController() : fLastFade(3.402820018375656e+38f) {}
    virtual ~BGShkMatFadeController();
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
};

template <class T, class B>
struct BSTDerivedCreator {
    virtual B* Create() const;
};

// src: PC_PDB_2019 0x140f9a920
template <class T, class B>
B* BSTDerivedCreator<T, B>::Create() const {
    return new T();
}

template BShkNonTransformController* BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::Create() const;
}   // namespace ns_BSTDerivedCreator_Create_BGShkMatFadeController

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
class BGShkMatFadeController;

// @f4 0x140f9a9b0  game/ai/animation/BGShkMatFadeController.cpp:92
struct BGShkMatFadeController {
    uint64_t unk00;
    uint64_t unk08;
    void* spTarget;
};

void* BGShkMatFadeController_QAVObjectTarget(BGShkMatFadeController* self) {
    return self->spTarget;
}

// @f4 0x140f9a9c0  game/ai/animation/BGShkMatFadeController.cpp:89
// BGShkMatFadeController_Reset: stores a constant dword at offset 0x18.
// src: reasoned â€” immediate dword store shape.
struct Self { void* f00; void* f08; void* spTarget; int fLastFade; };
void BGShkMatFadeController_Reset(Self* self) { self->fLastFade = 0x7f7fffee; }

// @f4 0x142be7f60
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'registerFadeController'

extern char IBSTCreator_BShkNonTransformController_vftable;
extern void* registerFadeController;

void atexit_registerFadeController()
{
    registerFadeController = &IBSTCreator_BShkNonTransformController_vftable;
}
