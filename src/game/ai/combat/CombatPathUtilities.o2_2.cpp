// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "BSScrapArray.h"
#include <stdint.h>
#include <float.h>

// @f4 0x141216a20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_61 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_60(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_60(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_61

// @f4 0x141216a70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_62 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for CombatObjectBase factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_61(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_62

// @f4 0x141216ac0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_63 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_62(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_62(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_63

// @f4 0x141216b10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_64 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_63(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_63(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_64

// @f4 0x141216b60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_65 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_64(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_64(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_65

// @f4 0x141216bb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_66 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_65(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_65(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_66

// @f4 0x141216c00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_67 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_66(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_66(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_67

// @f4 0x141216c50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_68 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_67(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_67(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_68

// @f4 0x141216ca0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_69 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_68(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_68(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_69

// @f4 0x141216cf0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_69(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_69(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_70

// @f4 0x141216d40
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_71 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_70(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_70(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_71

// @f4 0x141216d90
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_72 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_71(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_71(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_72

// @f4 0x141216de0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_73 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_72(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_72(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_73

// @f4 0x141216e30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_74 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_73(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_73(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_74

// @f4 0x141216e80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_75 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_74(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_74(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_75

// @f4 0x141216ed0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_76 {
struct MemoryManager;
class CombatObjectBase;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
    }
};

template class IBSTCreator<CombatObjectBase>;

IBSTCreator<CombatObjectBase>* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_75(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        IBSTCreator<CombatObjectBase>::operator delete(creator);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_76

// @f4 0x141216f20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_77 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_76(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_76(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_77

// @f4 0x141216f70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_78 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_77(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_77(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathUtilities_78

// @f4 0x141216fc0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141217010
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities_2(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities_2(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141217060
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_CombatPathUtilities {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x1412170b0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141217100
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities_2 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities_2(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities_2(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141217150
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities {
class MovementMessage;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_CombatPathMovementMessageEvent_CombatPathTeleportEvent_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x1412171a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_2 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x1412171f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_3 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_3

// @f4 0x141217240
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_4 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_4

// @f4 0x141217290
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_5 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_5

// @f4 0x1412172e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_6 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_6

// @f4 0x141217330
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_7 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_7

// @f4 0x141217380
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_8 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_8

// @f4 0x1412173d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_9 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_9

// @f4 0x141217420
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_10 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_10

// @f4 0x141217470
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_11 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_11

// @f4 0x1412174c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_12 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_12

// @f4 0x141217510
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_13 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_13

// @f4 0x141217560
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_14 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_14

// @f4 0x1412175b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_15 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_15

// @f4 0x141217600
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_16 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_16

// @f4 0x141217650
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_17 {
class CombatObjectBase;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for combat object factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_2(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_17

// @f4 0x1412176a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_18 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_18

// @f4 0x1412176f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_19 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationRefs@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_19

// @f4 0x141217740
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_20

// @f4 0x141217790
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_21 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyRetreat@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_21

// @f4 0x1412177e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_22 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_22

// @f4 0x141217830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_23 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_23

// @f4 0x141217880
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_24 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_24

// @f4 0x1412178d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_25 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_25

// @f4 0x141217920
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_26 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_26

// @f4 0x141217970
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_27 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_27

// @f4 0x1412179c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_28 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_28

// @f4 0x141217a10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_29 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_29

// @f4 0x141217a60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_30 {
extern const unsigned char IBSTCreator_CombatObjectBase_vftable[]; // IBSTCreator<CombatObjectBase>::`vftable'  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager::Instance cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;              // MemoryManager::Instance init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestOrbit,CombatPathDestinationLocation>,CombatObjectBase>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_3(void *thisPtr, int shouldDeallocate)
{
    *(const void **)thisPtr = IBSTCreator_CombatObjectBase_vftable;
    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_30

// @f4 0x141217ab0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_31 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_31

// @f4 0x141217b00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_32 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_32

// @f4 0x141217b50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_33 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_33

// @f4 0x141217ba0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_34 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_34

// @f4 0x141217bf0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_35 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_4(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_4(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_35

// @f4 0x141217c40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_36 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_36

// @f4 0x141217c90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_37 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_37

// @f4 0x141217ce0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_38 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_38

// @f4 0x141217d30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_39 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_39

// @f4 0x141217d80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_40 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_40

// @f4 0x141217dd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_41 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_41

// @f4 0x141217e20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_42 {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

class CombatObjectBase;

// Exact game template name so the automatic vptr store relocates to
// ??_7?$IBSTCreator@VCombatObjectBase@@@@6B@ (Q6 exception: RTTI-bound name).
template <class T>
struct IBSTCreator {
    IBSTCreator(int flags) throw() {
        __assume(this != 0);
        if (flags & 1) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
    virtual void Undefined();
};

IBSTCreator<CombatObjectBase>* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_5(IBSTCreator<CombatObjectBase>* self, int flags)
{
    __assume(self != 0);
    return new (self) IBSTCreator<CombatObjectBase>(flags);
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_42

// @f4 0x141217e70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_43 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_43

// @f4 0x141217ec0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_44 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_44

// @f4 0x141217f10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_45 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_45

// @f4 0x141217f60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_46 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_46

// @f4 0x141217fb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_47 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_47

// @f4 0x141218000
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_48 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_48

// @f4 0x141218050
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_49 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_49

// @f4 0x1412180a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_50 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_50

// @f4 0x1412180f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_51 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_6(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_6(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_51

// @f4 0x141218140
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_52 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_52

// @f4 0x141218190
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_53 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_53

// @f4 0x1412181e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_54 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_54

// @f4 0x141218230
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_55 {
// Scalar deleting destructor of the creator that builds
// CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> objects: resets the
// vtable to the IBSTCreator<CombatObjectBase> base and frees the block when bit 0 of the flags is set.

class CombatObjectBase;

// Creator interface of a factory.  src: RTTI
template <class T>
struct IBSTCreator {
    const void* const* vtable;
};

// IBSTCreator<CombatObjectBase> vtable.
extern const void* IBSTCreator_CombatObjectBase_vftable[];

class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// src: RTTI (vtable slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal,
// CombatPathDestinationRefs>, CombatObjectBase>)
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(
    IBSTCreator<CombatObjectBase>* creator, unsigned int flags)
{
    creator->vtable = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_55

// @f4 0x141218280
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_56 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_CombatPathDestinationFollowActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_56

// @f4 0x1412182d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_57 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_57

// @f4 0x141218320
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_58 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_58

// @f4 0x141218370
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_59 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_7(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_7(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_59

// @f4 0x1412183c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_60 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_60

// @f4 0x141218410
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_61 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_61

// @f4 0x141218460
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_62 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestHover_CombatPathDestinationNone_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_62

// @f4 0x1412184b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_63 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_63

// @f4 0x141218500
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_64 {
struct MemoryManager;
class CombatObjectBase;

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() throw() {}
};

class CombatPathCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatPathCreator* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_8(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatPathCreator* CombatPathCreator::BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_8(uint32_t flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_64

// @f4 0x141218550
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_65 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_65

// @f4 0x1412185a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_66 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_66

// @f4 0x1412185f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_67 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_9(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_9(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_67

// @f4 0x141218640
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_68 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_68

// @f4 0x141218690
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_69 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_69

// @f4 0x1412186e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_70 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_70

// @f4 0x141218730
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_71 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_71

// @f4 0x141218780
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_72 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_72

// @f4 0x1412187d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_73 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_73

// @f4 0x141218820
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_74 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_74

// @f4 0x141218870
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_75 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat_CombatPathingSearchPolicyStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_75

// @f4 0x1412188c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_76 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatApproachTargetPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_76

// @f4 0x141218910
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_77 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatFollowTargetPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_77

// @f4 0x141218960
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_78 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathingTweener_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathUtilities_78

// @f4 0x1412189b0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathUtilities {
struct MemoryManager;
struct Component;

struct Owner
{
    uint8_t unk00[0x1d0];
    uint8_t component[1];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);
void CombatPathingGoalPolicyFollow_dtor(void* component);
void CombatNavmeshSearch_dtor(Owner* owner);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: tears down the component and base, then frees the object when bit 0 of flags is set.
Owner* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathUtilities(Owner* owner, uint32_t flags)
{
    CombatPathingGoalPolicyFollow_dtor(owner->component);
    CombatNavmeshSearch_dtor(owner);
    if (flags & 1)
    {
        FreeMemory(owner);
    }
    return owner;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141218a20
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathUtilities_2 {
void CombatPathingGoalPolicyFollow_dtor(void* subobject);
void CombatNavmeshSearch_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatNavmeshSearchTOfCombatPathingGoalPolicyFollow; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatNavmeshSearchTOfCombatPathingGoalPolicyFollow(void* object, uint32_t flags) {
    CombatPathingGoalPolicyFollow_dtor(static_cast<unsigned char*>(object) + 0x1d0);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141218a90
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathUtilities {
void CombatPathingGoalPolicyFollow_dtor(void* subobject);
void CombatNavmeshSearch_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFollow; REASONED; destroys the object and conditionally releases its storage.
void* DeleteCombatNavmeshSearchTunnelOfCombatPathingGoalPolicyFollow(void* object, uint32_t flags) {
    CombatPathingGoalPolicyFollow_dtor(static_cast<unsigned char*>(object) + 0x1d0);
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141218b00
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathUtilities {
extern "C" void CombatRayCastPath_dtor(void* self);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void CombatPathBuilder_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls* CombatPathBuilderT_scalar_deleting_dtor_CombatPathUtilities(Cls* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        CombatRayCastPath_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x80);
    CombatPathBuilder_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141218bb0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void CombatPathT_dtor_CombatPathUtilities(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* CombatPathT_scalar_deleting_dtor_CombatPathUtilities(Obj* self, int flag)
{
    CombatPathT_dtor_CombatPathUtilities(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x141218c10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_159[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_160[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_159;
    path->destinationVtable = CombatPathT_vftable_160;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_2

// @f4 0x141218cb0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_3 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathFlightLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_144[];
void CombatPath_Fail(CombatPathFlightLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathFlightLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathFlightLocation* CombatPathFlightLocation_ScalarDeletingDestructor(CombatPathFlightLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_144;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_3

// @f4 0x141218d40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_4 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_151[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_152[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_151;
    path->destinationVtable = CombatPathT_vftable_152;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_4

// @f4 0x141218de0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_5 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_176[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_176;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_5

// @f4 0x141218e70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_6 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_172[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* path);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_172;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_6

// @f4 0x141218f10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_7 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_168[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_168;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_7

// @f4 0x141218fa0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_8 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_6(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_2(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_6(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_8

// @f4 0x141219000
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_9 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_7(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_3(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_7(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_9

// @f4 0x141219060
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_10 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_164[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_164;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_10

// @f4 0x1412190f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_11 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_140[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_140;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_11

// @f4 0x141219180
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_12 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_107[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_108[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_107;
    path->destinationVtable = CombatPathT_vftable_108;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_12

// @f4 0x141219220
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_13 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_92[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_92;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_13

// @f4 0x1412192b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_14 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_99[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_100[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_99;
    path->destinationVtable = CombatPathT_vftable_100;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_14

// @f4 0x141219350
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_15 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_136[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_136;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_15

// @f4 0x1412193e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_16 {
struct CombatPath;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPathT_dtor_CombatPathUtilities_11(CombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatPath* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_4(CombatPath* path, uint32_t flags)
{
    CombatPathT_dtor_CombatPathUtilities_11(path);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_16

// @f4 0x141219440
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_17 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_12(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_5(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_12(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_17

// @f4 0x1412194a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_18 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_13(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_6(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_13(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_18

// @f4 0x141219500
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_19 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_157[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_158[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_157;
    path->destinationVtable = CombatPathT_vftable_158;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_19

// @f4 0x1412195a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_20 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_143[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_143;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_20

// @f4 0x141219630
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_21 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_149[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_150[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_149;
    path->destinationVtable = CombatPathT_vftable_150;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_21

// @f4 0x1412196d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_22 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_175[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_175;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_22

// @f4 0x141219760
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_23 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_171[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* CombatPathT_SharedPathT_Path_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_171;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_23

// @f4 0x141219800
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_24 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_167[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_167;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_24

// @f4 0x141219890
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_25 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_18(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_7(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_18(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_25

// @f4 0x1412198f0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_26 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_19(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_8(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_19(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_26

// @f4 0x141219950
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_27 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_163[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_163;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_27

// @f4 0x1412199e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_28 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_139[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_139;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_28

// @f4 0x141219a70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_29 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_105[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_106[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_105;
    path->destinationVtable = CombatPathT_vftable_106;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_29

// @f4 0x141219b10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_30 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_91[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_91;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_30

// @f4 0x141219ba0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_31 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_97[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_98[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);
void CombatSharedPathT_CombatPath_dtor_void(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_97;
    path->destinationVtable = CombatPathT_vftable_98;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_void(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_31

// @f4 0x141219c40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_32 {
struct StraightCombatPath;
struct PathRequest;
struct MemoryManager;

struct PathRequestDispatch
{
    void (*destroy)(PathRequest*, unsigned);
};

struct PathRequest
{
    PathRequestDispatch* dispatch;
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            dispatch->destroy(this, 1);
    }
};

extern void* CombatPathT_vftable_135;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(StraightCombatPath* path);
void CombatSharedPathT_CombatPath_dtor_void(StraightCombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StraightCombatPath
{
    void** dispatch;
    uint64_t pathData08;
    uint32_t actorHandle;
    uint32_t state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    uint64_t pathData78;
    uint64_t pathData80;
    uint64_t pathData88;
    uint64_t pathData90;
    PathRequest* request;

    StraightCombatPath* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_9(unsigned deleteFlags);
};

StraightCombatPath* StraightCombatPath::CombatPathT_scalar_deleting_dtor_CombatPathUtilities_9(unsigned deleteFlags)
{
    dispatch = &CombatPathT_vftable_135;
    if (state - 1 <= 3)
        CombatPath_Fail(this);

    if (request)
        request->Release();
    CombatSharedPathT_CombatPath_dtor_void(this);

    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_32

// @f4 0x141219cd0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_33 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_23(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_10(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_23(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_33

// @f4 0x141219d30
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_34 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_24(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_11(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_24(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_34

// @f4 0x141219d90
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_35 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_179[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_180[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_179;
    path->destinationVtable = CombatPathT_vftable_180;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_35

// @f4 0x141219e40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_36 {
struct MemoryManager;

struct PathDestination
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct FlightRequest
{
    const void* dispatch;
    uint8_t requestState[0x38];
    PathDestination* destination;
};

struct FlightCombatPath
{
    const void* dispatch;
    uint64_t pathData;
    uint32_t actorHandle;
    uint32_t state;
    uint8_t coveredPathState[0x60];
    FlightRequest request;
};

extern const void* CombatPathT_vftable_155[];
extern const void* CombatPathT_vftable_156[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(FlightCombatPath* path);
void CombatCoveredPath_dtor(FlightCombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

FlightCombatPath* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_12(FlightCombatPath* path, uint32_t deletionFlags)
{
    path->dispatch = CombatPathT_vftable_155;
    path->request.dispatch = CombatPathT_vftable_156;
    if (path->state - 1u <= 3u)
        CombatPath_Fail(path);

    PathDestination* destination = path->request.destination;
    if (destination && !_InterlockedDecrement(&destination->references))
        destination->Destroy(1);

    CombatCoveredPath_dtor(path);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_36

// @f4 0x141219ee0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_37 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_142[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlight_DestinationLocation* CombatPathT_CoveredPath_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_142;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_37

// @f4 0x141219f70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_38 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_147[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_148[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlight_DestinationRef* CombatPathT_CoveredPath_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_147;
    path->destinationVtable = CombatPathT_vftable_148;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_38

// @f4 0x14121a010
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_39 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_174[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_174;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_39

// @f4 0x14121a0a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_40 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_170[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestHover_DestinationNone* path);
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestHover_DestinationNone* CombatPathT_CoveredPath_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_170;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_40

// @f4 0x14121a140
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_41 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_166[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestLanding_DestinationLocation* CombatPathT_CoveredPath_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_166;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_41

// @f4 0x14121a1d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_42 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_30(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_13(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_42

// @f4 0x14121a230
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_43 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_31(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_14(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_31(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_43

// @f4 0x14121a290
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_44 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_162[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* CombatPathT_CoveredPath_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_162;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_44

// @f4 0x14121a320
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_45 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_138[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_138;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_45

// @f4 0x14121a3b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_46 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_103[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_104[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationActor* CombatPathT_CoveredPath_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_103;
    path->destinationVtable = CombatPathT_vftable_104;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_46

// @f4 0x14121a450
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_47 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_90[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationLocation* CombatPathT_CoveredPath_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_90;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_47

// @f4 0x14121a4e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_48 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_95[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_96[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationRef* CombatPathT_CoveredPath_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_95;
    path->destinationVtable = CombatPathT_vftable_96;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_48

// @f4 0x14121a580
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_49 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_134[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_134;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_49

// @f4 0x14121a610
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_50 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_37(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_15(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_37(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_50

// @f4 0x14121a670
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_51 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_38(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_16(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_38(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_51

// @f4 0x14121a6d0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_52 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const CombatPathT_vftable_177[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_178[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void CombatPathingGoalPolicyFollow_dtor(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_177;
    path->destinationVtable = CombatPathT_vftable_178;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicyFollow_dtor(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_52

// @f4 0x14121a780
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_53 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_153[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_154[];
void CombatPath_Fail(CombatPathT_Path_RequestFlight_DestinationActor* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationActor* CombatPathT_Path_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_153;
    path->destinationVtable = CombatPathT_vftable_154;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_53

// @f4 0x14121a820
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_54 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_141[];
void CombatPath_Fail(CombatPathT_Path_RequestFlight_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationLocation* CombatPathT_Path_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_141;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_54

// @f4 0x14121a8b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_55 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_145[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_146[];
void CombatPath_Fail(CombatPathT_Path_RequestFlight_DestinationRef* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationRef* CombatPathT_Path_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_145;
    path->destinationVtable = CombatPathT_vftable_146;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_55

// @f4 0x14121a950
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_56 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_173[];
void CombatPath_Fail(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path);
void CombatPath_dtor(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlyingAttack_DestinationNone* CombatPathT_Path_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_173;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_56

// @f4 0x14121a9e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_57 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Intrusively counted object deleted through its first virtual (the deleting destructor).
class RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;  // 0x08
};

// Counted pointer released on destruction.
struct RefPointer
{
    ~RefPointer()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    RefObject* object;
};

struct PathSmoother;

void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(PathSmoother* smoother) throw();

// Path smoothing state torn down by its own routine.
struct PathSmoother
{
    ~PathSmoother() { BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor(this); }

    uint8_t data[0x10];
};

// Base combat path; its teardown runs out of line.  src: RTTI
class CombatPath
{
public:
    virtual void Update();

    uint8_t pad08[0xc];
    uint32_t state;  // 0x14
    uint8_t pad18[0x28];
};

void CombatPath_Fail(CombatPath* path) throw();
void CombatPath_dtor(CombatPath* path) throw();

class CombatPathRequestHover;
class CombatPathDestinationNone;

// Combat path specialised by request and destination type; cancels a running request on destruction.  src: RTTI
template <class Base, class Request, class Destination>
class CombatPathT : public Base
{
public:
    virtual ~CombatPathT()
    {
        if (this->state >= 1 && this->state <= 4)
            CombatPath_Fail(this);
    }

    RefPointer target;      // 0x40
    PathSmoother smoother;  // 0x48
};

// Hover path with no destination.
class HoverPath : public CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>
{
public:
    HoverPath* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_17(uint32_t flags);
};

// Deleting destructor: tears the path down to its base and frees it when asked to.
HoverPath* HoverPath::CombatPathT_scalar_deleting_dtor_CombatPathUtilities_17(uint32_t flags)
{
    this->CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::~CombatPathT();
    CombatPath_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_57

// @f4 0x14121aa80
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_58 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_165[];
void CombatPath_Fail(CombatPathT_Path_RequestLanding_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestLanding_DestinationLocation* CombatPathT_Path_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_165;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_58

// @f4 0x14121ab10
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_59 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_41(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_18(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_41(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_59

// @f4 0x14121ab70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_60 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_42(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_19(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_42(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_60

// @f4 0x14121abd0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_61 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_161[];
void CombatPath_Fail(CombatPathT_Path_RequestOrbit_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestOrbit_DestinationLocation* CombatPathT_Path_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_161;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_61

// @f4 0x14121ac60
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_62 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_137[];
void CombatPath_Fail(CombatPathT_Path_RequestRotatePath_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestRotatePath_DestinationLocation* CombatPathT_Path_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_137;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_62

// @f4 0x14121acf0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_63 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_101[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_102[];
void CombatPath_Fail(CombatPathT_Path_RequestStandard_DestinationActor* path);
void CombatPath_dtor(CombatPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStandard_DestinationActor* CombatPathT_Path_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_101;
    path->destinationVtable = CombatPathT_vftable_102;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_63

// @f4 0x14121ad90
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_64 {
struct MemoryManager;

struct PathDestination
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct LocationCombatPath
{
    const void* vtable;
    std::aligned_storage<0xc, 4>::type baseState;
    uint32_t status;
    std::aligned_storage<0x28, 8>::type requestState;
    PathDestination* destination;
};

extern const void* CombatPathT_vftable_89[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPath_Fail(LocationCombatPath* path);
void CombatPath_dtor(LocationCombatPath* path);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

LocationCombatPath* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_20(LocationCombatPath* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_89;
    if (path->status - 1u <= 3u)
        CombatPath_Fail(path);

    PathDestination* destination = path->destination;
    if (destination && _InterlockedDecrement(&destination->references) == 0)
        destination->Destroy(1);

    CombatPath_dtor(path);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, false);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_64

// @f4 0x14121ae20
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_65 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const CombatPathT_vftable_93[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_94[];
void CombatPath_Fail(CombatPathT_Path_RequestStandard_DestinationRef* path);
void CombatPath_dtor(CombatPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStandard_DestinationRef* CombatPathT_Path_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_Path_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_93;
    path->destinationVtable = CombatPathT_vftable_94;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_65

// @f4 0x14121aec0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_66 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_133[];
void CombatPath_Fail(CombatPathT_Path_RequestStraightPath_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStraightPath_DestinationLocation* CombatPathT_Path_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_133;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_66

// @f4 0x14121af50
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_67 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPathUtilities_47(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_21(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPathUtilities_47(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_67

// @f4 0x14121afb0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_68 {
// CombatPathT_scalar_deleting_dtor_CombatPathUtilities_22: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* CombatPathT_scalar_deleting_dtor_CombatPathUtilities_22(unsigned int a_flags);

    void CombatPathT_dtor_CombatPathUtilities_48();
};

CombatValueNode* CombatValueNode::CombatPathT_scalar_deleting_dtor_CombatPathUtilities_22(unsigned int a_flags)
{
    CombatPathT_dtor_CombatPathUtilities_48();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPathUtilities_68

// @f4 0x14121b010
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathUtilities {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member168
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168 k168;
};
void CombatPathingGoalPolicyFollow_dtor(void* apThis);
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathUtilities(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicyFollow_dtor(&apThis->k168);
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathUtilities

// @f4 0x14121b080
namespace ns_CombatFollowTargetPathController_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x10];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatObjectBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatFollowTargetPathController_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    CombatObjectBase_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatFollowTargetPathController_scalar_deleting_dtor

// @f4 0x14121b110
namespace ns_CombatPathingTweener_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingTweener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatPathingTweener_scalar_deleting_dtor

// @f4 0x14121b180
namespace ns_BSTArray_BSTTuple3_unsigned_int_float_NiPoint3_BSTArrayHeapAllocator_Add {
struct Object;
struct Object2;
struct Point3;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Point3
{
    unsigned int x; // +0x0
    unsigned int y; // +0x4
    unsigned int z; // +0x8
};

struct Object2
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    Point3 m8; // +0x8
};

struct Object3
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    Point3 m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_BSTTuple3_unsigned_int_float_NiPoint3_BSTArrayHeapAllocator_Add(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    unsigned int value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&aValue->m10, &tmp, value, 0x14);
    uint64_t index = (uint32_t)result;
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)aValue->m0 + index * 20);
        if (sub != 0)
        {
            sub->m0 = apArg1->m0;
            sub->m4 = apArg1->m4;
            sub->m8 = apArg1->m8;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple3_unsigned_int_float_NiPoint3_BSTArrayHeapAllocator_Add

// @f4 0x14121b200
namespace ns_BSTArray_Add_CombatPathUtilities {
// The same machine code as BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>::Add(BSTTuple<uint,uint>&) (0x1403890f0); the declarations below are named after that copy's types.

// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_CombatPathUtilities(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::BSTArray_Add_CombatPathUtilities(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatPathUtilities

// @f4 0x14121b270
namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_Add {
// BSTTuple<BGSWorldLocation,float>
struct BSTTupleBGSWorldLocationFloat {
    BSTTupleBGSWorldLocationFloat(const BSTTupleBGSWorldLocationFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint64_t value3;
    uint32_t value4;
};

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSWorldLocationFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSWorldLocationFloatArray::Add(const BSTTupleBGSWorldLocationFloat& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSWorldLocationFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSWorldLocationFloat*>(data)[index]) BSTTupleBGSWorldLocationFloat(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSWorldLocation_float_BSTArrayHeapAllocator_Add

// @f4 0x14121bd40
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathUtilities {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathUtilities(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathUtilities

// @f4 0x14121bda0
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathUtilities_2 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathUtilities_2(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathUtilities_2

// @f4 0x14121be00
namespace ns_BSTArray_AddUninitialized_CombatPathUtilities {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTuple3UintFloatNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSTTuple3<uint,float,NiPoint3>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatPathUtilities

// @f4 0x14121be40
namespace ns_BSTArray_AddUninitialized_CombatPathUtilities_2 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatPathUtilities_2

// @f4 0x14121be80
namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_AddUninitialized {
struct BSPathingStart;  // BSPathingStart
class ScrapHeap;

// BSTArray<BSPathingStart, BSScrapArrayAllocator>
struct BSPathingStartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingStartArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSPathingStart) */);
}
}   // namespace ns_BSTArray_BSPathingStart_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14121bec0
namespace ns_BSPathingSolution_AddVirtualPathingNode_BSPathingLocation_u_char {
extern "C" void* BSPathingLocation_ctor_BSPathingLocation(void* self);
extern "C" void BSTArray_Add_BSPathingLocation_u_char(void* self, void* a, uint8_t b);

extern "C" void BSPathingSolution_AddVirtualPathingNode_BSPathingLocation_u_char(void* self, void* a, uint8_t b)
{
    uint8_t buf[0x30];
    void* r = BSPathingLocation_ctor_BSPathingLocation(buf);
    BSTArray_Add_BSPathingLocation_u_char(reinterpret_cast<uint8_t*>(self) + 8, r, b);
}
}   // namespace ns_BSPathingSolution_AddVirtualPathingNode_BSPathingLocation_u_char

// @f4 0x14121cd70
namespace ns_CombatPathT_BuildPath_CombatPathUtilities {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathUtilities(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities(char* rcx)
{
    return CombatPathRequest_Build_CombatPathUtilities(rcx + 280, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities

// @f4 0x14121cd80
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_2 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_2(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_2

// @f4 0x14121cd90
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_3 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_3(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_3

// @f4 0x14121cda0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_4 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_4(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_4

// @f4 0x14121cdb0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_5 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_5(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_5

// @f4 0x14121cdc0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_6 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_6(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_6

// @f4 0x14121cdd0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_7 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_7(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_7

// @f4 0x14121cde0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_8 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_8(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_8

// @f4 0x14121cdf0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_9 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_9(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_9

// @f4 0x14121ce00
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_10 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_10(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_10

// @f4 0x14121ce10
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_11 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_11(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_11

// @f4 0x14121ce20
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_12 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_12(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_12

// @f4 0x14121ce30
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_13 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_13(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_13

// @f4 0x14121ce40
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_14 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_14(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_14

// @f4 0x14121ce50
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_15 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_15(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_15

// @f4 0x14121ce60
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_16 {
void CombatPathRequest_CombatPathingRequestMultiGoal_Build(void *adjusted, void *original);

void CombatPathT_BuildPath_CombatPathUtilities_16(void *object) {
  CombatPathRequest_CombatPathingRequestMultiGoal_Build(static_cast<char *>(object) + 0xd0, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_16

// @f4 0x14121ce70
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_17 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_17(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 288, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_17

// @f4 0x14121ce80
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_18 {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathUtilities(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_18(char* rcx)
{
    return CombatPathRequest_Build_CombatPathUtilities(rcx + 224, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_18

// @f4 0x14121ce90
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_19 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_19(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_19

// @f4 0x14121cea0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_20 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_20(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_20

// @f4 0x14121ceb0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_21 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_21(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_21

// @f4 0x14121cec0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_22 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_22(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_22

// @f4 0x14121ced0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_23 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_23(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_23

// @f4 0x14121cee0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_24 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_24(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_24

// @f4 0x14121cef0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_25 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_25(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_25

// @f4 0x14121cf00
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_26 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_26(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_26

// @f4 0x14121cf10
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_27 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_27(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_27

// @f4 0x14121cf20
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_28 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_28(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_28

// @f4 0x14121cf30
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_29 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_29(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_29

// @f4 0x14121cf40
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_30 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_30(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_30

// @f4 0x14121cf50
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_31 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_31(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_31

// @f4 0x14121cf60
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_32 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_32(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_32

// @f4 0x14121cf70
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_33 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_33(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_33

// @f4 0x14121cf80
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_34 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_34(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 232, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_34

// @f4 0x14121cf90
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_35 {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathUtilities(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_35(char* rcx)
{
    return CombatPathRequest_Build_CombatPathUtilities(rcx + 192, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_35

// @f4 0x14121cfa0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_36 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_36(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_36

// @f4 0x14121cfb0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_37 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_37(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_37

// @f4 0x14121cfc0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_38 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_38(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_38

// @f4 0x14121cfd0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_39 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_39(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_39

// @f4 0x14121cfe0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_40 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_40(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_40

// @f4 0x14121cff0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_41 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_41(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_41

// @f4 0x14121d000
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_42 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_42(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_42

// @f4 0x14121d010
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_43 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_43(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_43

// @f4 0x14121d020
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_44 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_44(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_44

// @f4 0x14121d030
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_45 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_45(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_45

// @f4 0x14121d040
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_46 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_46(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_46

// @f4 0x14121d050
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_47 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_47(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_47

// @f4 0x14121d060
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_48 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_48(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_48

// @f4 0x14121d070
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_49 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_49(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_49

// @f4 0x14121d080
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_50 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_50(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_50

// @f4 0x14121d090
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_51 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_51(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 200, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_51

// @f4 0x14121d0a0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_52 {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathUtilities(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_52(char* rcx)
{
    return CombatPathRequest_Build_CombatPathUtilities(rcx + 136, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_52

// @f4 0x14121d0b0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_53 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_BuildPath_CombatPathUtilities_53();
};

void CombatPathRequestAdapter_PathingRequestFly_Build(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_BuildPath_CombatPathUtilities_53()
{
    CombatPathRequestAdapter_PathingRequestFly_Build(&member, this);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_53

// @f4 0x14121d0c0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_54 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_54(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_54

// @f4 0x14121d0d0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_55 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFly_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_55(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFly_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_55

// @f4 0x14121d0e0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_56 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyAction_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_56(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyAction_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_56

// @f4 0x14121d0f0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_57 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyHover_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_57(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyHover_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_57

// @f4 0x14121d100
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_58 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyLand_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_58(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyLand_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_58

// @f4 0x14121d110
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_59 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_59(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_59

// @f4 0x14121d120
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_60 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_60(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_60

// @f4 0x14121d130
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_61 {
// src: reasoned name

void* CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_61(char* rcx)
{
    return CombatPathRequestAdapter_PathingRequestFlyOrbit_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_61

// @f4 0x14121d140
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_62 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_62(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_62

// @f4 0x14121d150
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_63 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CombatPathT_BuildPath_CombatPathUtilities_63();
};

void CombatPathRequest_CombatPathingRequestStandard_Build(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::CombatPathT_BuildPath_CombatPathUtilities_63()
{
    CombatPathRequest_CombatPathingRequestStandard_Build(&member, this);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_63

// @f4 0x14121d160
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_64 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_64(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_64

// @f4 0x14121d170
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_65 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestStandard_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_65(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestStandard_Build(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_65

// @f4 0x14121d180
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_66 {
// src: reasoned name

void* CombatPathRequestStraightPath_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_66(char* rcx)
{
    return CombatPathRequestStraightPath_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_66

// @f4 0x14121d190
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_67 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_67(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_67

// @f4 0x14121d1a0
namespace ns_CombatPathT_BuildPath_CombatPathUtilities_68 {
// src: reasoned name

void* CombatPathRequest_CombatPathingRequestMultiGoal_Build(void*, void*);

void* CombatPathT_BuildPath_CombatPathUtilities_68(char* rcx)
{
    return CombatPathRequest_CombatPathingRequestMultiGoal_Build(rcx + 144, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPathUtilities_68

// @f4 0x14121d1b0
namespace ns_BSTArray_Clear_CombatPathUtilities {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTuple3UintFloatNiPoint3Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatPathUtilities

// @f4 0x14121d1e0
namespace ns_CombatPathingSolution_Clear {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

struct BSPathingSolution
{
    volatile long refCount;
};

extern "C" void BSPathingSolution_dtor(BSPathingSolution* obj);
extern "C" void MemoryManager_UpdateInitState(void* manager, int* initState);
extern "C" void MemoryManager_Deallocate(void* manager, void* ptr, bool free);

class CombatPathingSolution
{
public:
    BSPathingSolution* spPath;
    float fPosition;

    void Clear();
};

// src: PC_PDB_2019 0x14121d1e0
void CombatPathingSolution::Clear()
{
    BSPathingSolution* path = spPath;
    int zero = 0;
    CombatPathingSolution* self = this;
    if (path)
    {
        spPath = nullptr;
        if (_InterlockedDecrement(&path->refCount) == 0)
        {
            BSPathingSolution_dtor(path);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, false);
            *reinterpret_cast<int*>(&self->fPosition) = zero;
        }
    }
    *reinterpret_cast<int*>(&self->fPosition) = zero;
}
}   // namespace ns_CombatPathingSolution_Clear

// @f4 0x14121d260
namespace ns_CombatPathRequest_CloneRequest_CombatPathUtilities {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_void_CombatPathUtilities(void* mem);
}

struct _14121d260_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14121d260_Ref* other);
    long refCount;
};

struct _14121d260_Ptr {
    _14121d260_Ref* ptr;
    _14121d260_Ref* Assign(_14121d260_Ref* rhs) {
        _14121d260_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1e8, attaches it, and updates the pointer.
// src: reasoned name
_14121d260_Ref* AttachNewChild(_14121d260_Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    _14121d260_Ref* obj = mem ? (_14121d260_Ref*)CombatPathingRequestGeneric_ctor_void_CombatPathUtilities(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathUtilities

// @f4 0x14121d320
namespace ns_CombatPathRequest_CombatPathingRequestAdapter_CloneRequest {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class CombatPathingRequest;

void CombatPathingRequest_ctor(CombatPathingRequest* request) throw();

// A combat pathing request (reference counted); slot 2 copies its settings into another request.  src: RTTI
class __declspec(novtable) CombatPathingRequest
{
public:
    CombatPathingRequest() { CombatPathingRequest_ctor(this); }

    virtual void DeleteThis(uint32_t flags);
    virtual void Function01();
    virtual void CopyTo(CombatPathingRequest* other);

    long refCount;  // 0x08
    uint8_t pad0c[0x168 - 0x0c];
};

// Counted pointer to a pathing request.
struct RequestPointer
{
    RequestPointer() : request(0) {}

    CombatPathingRequest* request;

    RequestPointer& operator=(CombatPathingRequest* newRequest)
    {
        CombatPathingRequest* old = request;
        if (newRequest != old)
        {
            if (newRequest)
                _InterlockedIncrement(&newRequest->refCount);
            request = newRequest;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }

    CombatPathingRequest* CombatPathRequest_CombatPathingRequestAdapter_CloneRequest();
};

// Request that adapts another pathing request.  src: RTTI
class CombatPathingRequestAdapter : public CombatPathingRequest
{
public:

    virtual void DeleteThis(uint32_t flags);

    RequestPointer adapted;  // 0x168
};

// Replaces the request with an adapter carrying a copy of its settings; returns the new request.
CombatPathingRequest* RequestPointer::CombatPathRequest_CombatPathingRequestAdapter_CloneRequest()
{
    void* memory = GameHeapAlloc(sizeof(CombatPathingRequestAdapter));
    CombatPathingRequestAdapter* adapter = memory ? new (memory) CombatPathingRequestAdapter() : 0;
    request->CopyTo(adapter);
    *this = adapter;
    return request;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestAdapter_CloneRequest

// @f4 0x14121d3f0
namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestMultiGoal_ctor(void* mem);
}

struct _14121d3f0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14121d3f0_Ref* other);
    long refCount;
};

struct _14121d3f0_Ptr {
    _14121d3f0_Ref* ptr;
    _14121d3f0_Ref* Assign(_14121d3f0_Ref* rhs) {
        _14121d3f0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1a0, attaches it, and updates the pointer.
// src: reasoned name
_14121d3f0_Ref* AttachNewChild(_14121d3f0_Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1a0, 0, false);
    _14121d3f0_Ref* obj = mem ? (_14121d3f0_Ref*)CombatPathingRequestMultiGoal_ctor(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest

// @f4 0x14121d4b0
namespace ns_CombatPathRequest_CombatPathingRequestStandard_CloneRequest {
// Memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];
// Memory-manager shutdown state.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
// Prepares the memory manager for an allocation.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* heap, void* state);
// Base constructor of the pathing request.  src: reasoned name
extern "C" void CombatPathingRequest_ctor(void* obj);
// Vtable installed by the derived pathing request.  src: RTTI (class key)
extern "C" char CombatPathingRequestStandard_vftable[];

// Pathing request object: refcounted at +8.  src: reasoned name
struct PathRequest {
    void** vtable;          // +0
    volatile long refs;     // +8
    char pad00c[0x160];
};

// Virtual table of the pathing request.  src: reasoned name
struct PathVtbl {
    void (*destroy)(PathRequest* self, int flags);      // +0
    void* pad008;
    void (*notify)(PathRequest* self, PathRequest* other);   // +0x10
};

// Creates a standard pathing request and installs it in the slot.  src: reasoned name
PathRequest* CombatPathRequest_CombatPathingRequestStandard_CloneRequest(PathRequest** slot)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    PathRequest* obj = (PathRequest*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x168, 0, false);
    if (obj) {
        CombatPathingRequest_ctor(obj);
        obj->vtable = (void**)CombatPathingRequestStandard_vftable;
    } else {
        obj = 0;
    }

    PathRequest* old = *slot;
    ((PathVtbl*)old->vtable)->notify(old, obj);

    PathRequest* current = *slot;
    if (obj != current) {
        if (obj)
            _InterlockedIncrement(&obj->refs);
        *slot = obj;
        if (current) {
            if (_InterlockedDecrement(&current->refs) == 0)
                ((PathVtbl*)current->vtable)->destroy(current, 1);
            return *slot;
        }
        return obj;
    }
    return current;
}
}   // namespace ns_CombatPathRequest_CombatPathingRequestStandard_CloneRequest

// @f4 0x14121d570
namespace ns_CombatPathRequestGeneric_CloneRequest {
uint64_t CombatPathRequest_CloneRequest_CombatPathUtilities();
uint64_t CombatPathingGoalPolicyFollow_Update(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_CloneRequest()
{
    const uint64_t callResult1 = CombatPathRequest_CloneRequest_CombatPathUtilities();
    CombatPathingGoalPolicyFollow_Update(callResult1 + 0x168, callResult1);
    return callResult1;
}
}   // namespace ns_CombatPathRequestGeneric_CloneRequest

// @f4 0x14121d5a0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities {
char* CombatPathRequest_CloneRequest_CombatPathUtilities(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatPathUtilities(char* arg0)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathUtilities((arg0 + 0x118));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities

// @f4 0x14121d5d0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_2(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_2

// @f4 0x14121d5e0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_3 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_3(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_3

// @f4 0x14121d5f0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_4(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_4

// @f4 0x14121d600
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_5 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_5(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_5

// @f4 0x14121d610
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_6 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_6(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_6

// @f4 0x14121d620
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_7 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_7(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_7

// @f4 0x14121d630
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_8 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_8(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_8

// @f4 0x14121d640
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_9(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_9

// @f4 0x14121d650
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_10(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_10

// @f4 0x14121d660
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_11 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_11(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_11

// @f4 0x14121d670
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_12(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_12

// @f4 0x14121d680
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_13 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_13(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_13

// @f4 0x14121d690
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_14 {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_14(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m108);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_14

// @f4 0x14121d6a0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_15 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_15(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_15

// @f4 0x14121d6b0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_16 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_16(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_16

// @f4 0x14121d6c0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_17 {
struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120; // +0x120
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_17(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m120);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_17

// @f4 0x14121d6d0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_18 {
char* CombatPathRequest_CloneRequest_CombatPathUtilities(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatPathUtilities_18(char* arg0)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathUtilities((arg0 + 0xE0));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_18

// @f4 0x14121d700
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_19 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_19(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_19

// @f4 0x14121d710
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_20 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_20(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_20

// @f4 0x14121d720
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_21 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_21(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_21

// @f4 0x14121d730
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_22 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_22(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_22

// @f4 0x14121d740
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_23 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_23(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_23

// @f4 0x14121d750
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_24 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_24(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_24

// @f4 0x14121d760
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_25 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_25(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_25

// @f4 0x14121d770
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_26 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_26(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_26

// @f4 0x14121d780
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_27 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_27(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_27

// @f4 0x14121d790
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_28 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_28(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_28

// @f4 0x14121d7a0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_29 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_29(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_29

// @f4 0x14121d7b0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_30 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_30(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_30

// @f4 0x14121d7c0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_31 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_31(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_31

// @f4 0x14121d7d0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_32 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_32(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_32

// @f4 0x14121d7e0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_33 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_33(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_33

// @f4 0x14121d7f0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_34 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_34(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->me8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_34

// @f4 0x14121d800
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_35 {
char* CombatPathRequest_CloneRequest_CombatPathUtilities(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatPathUtilities_35(char* arg0)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathUtilities((arg0 + 0xC0));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_35

// @f4 0x14121d830
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_36 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_36(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_36

// @f4 0x14121d840
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_37 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_37(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_37

// @f4 0x14121d850
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_38 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_38(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_38

// @f4 0x14121d860
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_39 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_39(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_39

// @f4 0x14121d870
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_40 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_40(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_40

// @f4 0x14121d880
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_41 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_41(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_41

// @f4 0x14121d890
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_42 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_42(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_42

// @f4 0x14121d8a0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_43 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_43(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_43

// @f4 0x14121d8b0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_44 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_44(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_44

// @f4 0x14121d8c0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_45 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_45(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_45

// @f4 0x14121d8d0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_46 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_46(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_46

// @f4 0x14121d8e0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_47 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_47(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_47

// @f4 0x14121d8f0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_48 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_48(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->mb0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_48

// @f4 0x14121d900
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_49 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_49(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_49

// @f4 0x14121d910
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_50 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_50(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_50

// @f4 0x14121d920
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_51 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_51(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->mc8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_51

// @f4 0x14121d930
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_52 {
char* CombatPathRequest_CloneRequest_CombatPathUtilities(char*);
void CombatPathingGoalPolicyFollow_Update(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CombatPathT_CloneRequest_CombatPathUtilities_52(char* arg0)
{
    char* result1 = CombatPathRequest_CloneRequest_CombatPathUtilities((arg0 + 0x88));
    CombatPathingGoalPolicyFollow_Update((result1 + 0x168), result1);
    return result1;
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_52

// @f4 0x14121d960
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_53 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_53(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_53

// @f4 0x14121d970
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_54 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_54(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_54

// @f4 0x14121d980
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_55 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_55(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_55

// @f4 0x14121d990
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_56 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_56(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_56

// @f4 0x14121d9a0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_57 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_57(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_57

// @f4 0x14121d9b0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_58 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_58(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_58

// @f4 0x14121d9c0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_59 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_59(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_59

// @f4 0x14121d9d0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_60 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_60(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_60

// @f4 0x14121d9e0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_61 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_61(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestAdapter_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_61

// @f4 0x14121d9f0
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_62 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_62(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_62

// @f4 0x14121da00
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_63 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_63(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_63

// @f4 0x14121da10
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_64 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_64(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_64

// @f4 0x14121da20
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_65 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_65(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_65

// @f4 0x14121da30
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_66 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestStandard_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_66(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestStandard_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_66

// @f4 0x14121da40
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_67 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_67(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_67

// @f4 0x14121da50
namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_68 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(void*);

void CombatPathT_CloneRequest_CombatPathUtilities_68(Object* apArg1)
{
    CombatPathRequest_CombatPathingRequestMultiGoal_CloneRequest(&apArg1->m90);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPathUtilities_68

// @f4 0x14121da60
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathUtilities {
void CombatPathingRequest_CopyTo(char*);
void CombatPathingGoalPolicyFollow_operator_assign(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void CombatPathingRequestGeneric_CopyTo_CombatPathUtilities(char* p0, char* p1)
{
    CombatPathingRequest_CopyTo(p0);
    CombatPathingGoalPolicyFollow_operator_assign((p1 + 0x168), (p0 + 0x168));
    char* v3 = *reinterpret_cast<char**>((p0 + 0x1D0));
    *reinterpret_cast<char**>((p1 + 0x1D0)) = v3;
    char* v4 = *reinterpret_cast<char**>((p0 + 0x1D8));
    *reinterpret_cast<char**>((p1 + 0x1D8)) = v4;
    char* v5 = *reinterpret_cast<char**>((p0 + 0x1E0));
    *reinterpret_cast<char**>((p1 + 0x1E0)) = v5;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathUtilities

// @f4 0x14121dac0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CombatPathMovementMessageEvent_CombatPathTeleportEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
}

void* BSTDerivedCreator_Create_CombatPathUtilities(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = CombatPathMovementMessageEvent_CombatPathTeleportEvent_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities

// @f4 0x14121db20
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_2 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_2

// @f4 0x14121db70
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_3 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_3(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_3(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_3

// @f4 0x14121dbc0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_4 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_5(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_5(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_4

// @f4 0x14121dc10
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_5 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_7(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_7(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_5

// @f4 0x14121dc60
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_6 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_9(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_9(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_6

// @f4 0x14121dcb0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_7 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void CombatPathRequestFlyingAttack_ctor_void(void* self) throw();

class CombatObjectBase
{
};

class CombatCoveredPath
{
};

template <class Path>
class CombatSharedPathT
{
};

class CombatPathRequestFlyingAttack
{
};

class CombatPathDestinationNone
{
};

class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void() throw();
    virtual void Dummy0();

    char pad08[0xd0 - 8];
};

class __declspec(novtable) CombatPathData : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void
{
public:
    CombatPathData() throw() { CombatPathRequestFlyingAttack_ctor_void(member); }

    char member[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestFlyingAttack,
                    CombatPathDestinationNone> FlyingAttackPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FlyingAttackPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FlyingAttackPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_7

// @f4 0x14121dd20
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_8 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatCoveredPath_ctor_void(char*);
void CombatPathRequestHover_ctor_void(char*);
extern char CombatPathT_vftable_172[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathUtilities_3()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xF0, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatCoveredPath_ctor_void(result3);
        CombatPathRequestHover_ctor_void((result3 + 0xD0));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_172;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_8

// @f4 0x14121dd90
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_9 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_15(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_15(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_9

// @f4 0x14121dde0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_10 {
extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

class CombatObjectBase;

// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>, CombatObjectBase>, virtual slot 1: creates the multi-goal path object (shared
// path base, no goals, empty location list).

class CombatCoveredPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatCoveredPath_ctor_void(CombatSharedPathT<CombatCoveredPath>* path) throw();   // CombatSharedPathT<CombatCoveredPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatCoveredPath_ctor_void(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0xd0 - 0x08];
};

// src: RTTI (CombatPathRequestMultiGoal)
class CombatPathRequestMultiGoal
{
public:
    CombatPathRequestMultiGoal() : goals(0) {}

    void* goals;   // +00
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct NiPoint3;

// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal,
                                             CombatPathDestinationLocations>,
                                 CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_10

// @f4 0x14121de70
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_11 {
extern uint8_t CombatPathT_vftable_119[];
extern uint8_t CombatPathT_vftable_120[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatSharedPathT_CombatCoveredPath_ctor_void(uint64_t);
void CombatPathDestinationRefs_ctor_void(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathUtilities_4(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0x128),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatSharedPathT_CombatCoveredPath_ctor_void((uint64_t)(destination1));
    destination1[0x24] = 0;
    CombatPathDestinationRefs_ctor_void((uint64_t)(destination1 + 0x1a));
    *destination1 = (uint64_t)CombatPathT_vftable_119;
    destination1[0x1a] = (uint64_t)CombatPathT_vftable_120;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_11

// @f4 0x14121df10
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_12 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_20(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x100, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_20(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_12

// @f4 0x14121df60
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_13 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_22(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_22(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_13

// @f4 0x14121dfb0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_14 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_24(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_24(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_14

// @f4 0x14121e000
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_15 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_26(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_26(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_15

// @f4 0x14121e050
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_16 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_28(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_28(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_16

// @f4 0x14121e0a0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_17 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_30(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_30(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_17

// @f4 0x14121e0f0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_18 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class CombatObjectBase
{
};


// Stand-in for the CombatPath base (src: RTTI); its constructor is CombatSharedPathT_CombatCoveredPath_ctor_void.
class CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void
{
public:
    CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void() throw();
    virtual ~CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void();

    char pad08[0xd0 - 0x8];
};

struct MemberA_CombatPathRequestWeightedMultiGoal_ctor_void { MemberA_CombatPathRequestWeightedMultiGoal_ctor_void() throw(); char data[0x20]; };

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class BSTArray_14121e0f0 : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray_14121e0f0() throw() {}
};

class CombatCoveredPath;
class CombatPathRequestWeightedMultiGoal;
class CombatPathDestinationLocations;
template <class Path> class CombatSharedPathT;

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathBase_CombatSharedPathT_CombatCoveredPath_ctor_void, public MemberA_CombatPathRequestWeightedMultiGoal_ctor_void, public BSTArray_14121e0f0<void*>
{
public:
    CombatPathT() throw() {}
    virtual ~CombatPathT();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestWeightedMultiGoal,
                    CombatPathDestinationLocations> WeightedPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<WeightedPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new WeightedPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_18

// @f4 0x14121e180
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_19 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatCoveredPath_ctor_void(char*);
void CombatPathRequestWeightedMultiGoal_ctor_void(char*);
void CombatPathDestinationRefs_ctor_void(char*);
extern char CombatPathT_vftable_131[];
extern char CombatPathT_vftable_132[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathUtilities_6()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatCoveredPath_ctor_void(result3);
        CombatPathRequestWeightedMultiGoal_ctor_void((result3 + 0x120));
        CombatPathDestinationRefs_ctor_void((result3 + 0xD0));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_131;
        *reinterpret_cast<char**>((result3 + 0xD0)) = CombatPathT_vftable_132;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_19

// @f4 0x14121e220
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_20 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_35(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x168, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_35(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_20

// @f4 0x14121e270
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_21 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_36(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_36(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_21

// @f4 0x14121e2c0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_22 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_38(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_38(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_22

// @f4 0x14121e310
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_23 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_40(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_40(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_23

// @f4 0x14121e360
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_24 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_42(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_42(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_24

// @f4 0x14121e3b0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_25 {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void CombatPathRequestFlyingAttack_ctor_void(void* self) throw();

class CombatObjectBase
{
};

class CombatPath
{
};

template <class Path>
class CombatSharedPathT
{
};

class CombatPathRequestFlyingAttack
{
};

class CombatPathDestinationNone
{
};

class CombatPathBase_CombatSharedPathT_CombatPath_ctor_void
{
public:
    CombatPathBase_CombatSharedPathT_CombatPath_ctor_void() throw();
    virtual void Dummy0();

    char pad08[0x98 - 8];
};

class __declspec(novtable) CombatPathData : public CombatPathBase_CombatSharedPathT_CombatPath_ctor_void
{
public:
    CombatPathData() throw() { CombatPathRequestFlyingAttack_ctor_void(member98); }

    char member98[0x10];
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPathData
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestFlyingAttack,
                    CombatPathDestinationNone> FlyingAttackPath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FlyingAttackPath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FlyingAttackPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_25

// @f4 0x14121e420
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_26 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatPath_ctor_void(char*);
void CombatPathRequestHover_ctor_void(char*);
extern char CombatPathT_vftable_171[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathUtilities_8()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xB8, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatPath_ctor_void(result3);
        CombatPathRequestHover_ctor_void((result3 + 0x98));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_171;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_26

// @f4 0x14121e490
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_27 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_48(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_48(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_27

// @f4 0x14121e4e0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_28 {
extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

class CombatObjectBase;

// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal,
// CombatPathDestinationLocations>, CombatObjectBase>, virtual slot 1: creates the multi-goal path object (shared
// path base, no goals, empty location list).

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_void(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_void(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0x98 - 0x08];
};

// src: RTTI (CombatPathRequestMultiGoal)
class CombatPathRequestMultiGoal
{
public:
    CombatPathRequestMultiGoal() : goals(0) {}

    void* goals;   // +00
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase()

// A BSTArray<T, BSTArrayHeapAllocator> as its constructor sees it.  src: reasoned name (layout from BSTArray.h)
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct NiPoint3;

// src: RTTI (CombatPathDestinationLocations)
class CombatPathDestinationLocations
{
public:
    HeapArray<NiPoint3> locations;   // +00
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal,
                                             CombatPathDestinationLocations>,
                                 CombatObjectBase>;
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_28

// @f4 0x14121e570
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_29 {
extern uint8_t CombatPathT_vftable_117[];
extern uint8_t CombatPathT_vftable_118[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatSharedPathT_CombatPath_ctor_void(uint64_t);
void CombatPathDestinationRefs_ctor_void(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathUtilities_9(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xf0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatSharedPathT_CombatPath_ctor_void((uint64_t)(destination1));
    destination1[0x1d] = 0;
    CombatPathDestinationRefs_ctor_void((uint64_t)(destination1 + 0x13));
    *destination1 = (uint64_t)CombatPathT_vftable_117;
    destination1[0x13] = (uint64_t)CombatPathT_vftable_118;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_29

// @f4 0x14121e610
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_30 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_53(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_53(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_30

// @f4 0x14121e660
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_31 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_55(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_55(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_31

// @f4 0x14121e6b0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_32 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_57(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_57(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_32

// @f4 0x14121e700
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_33 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_59(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_59(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_33

// @f4 0x14121e750
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_34 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_61(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_61(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_34

// @f4 0x14121e7a0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_35 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_63(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_63(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_35

// @f4 0x14121e7f0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_36 {
// Engine heap manager and its initialisation state.
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations@@@@6B@
extern const void* CombatPathT_vftable_123[];

struct CombatSharedPath;
struct CombatPathDestinations;
// CombatSharedPathT<CombatPath> constructor.
void CombatSharedPathT_CombatPath_ctor_void(CombatSharedPath* path);
CombatPathDestinations* CombatPathRequestWeightedMultiGoal_ctor_void(CombatPathDestinations* destinations);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct CombatPathDestinations
{
    void* unk00;
    BSTArrayHeapAllocator unk08;
    BSTArrayBase unk18;
};

struct CombatPathArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// CombatSharedPathT<CombatPath>, fields as its constructor sets them.
struct CombatSharedPath
{
    const void* const* vtable;      // 00
    uint32_t refCount;              // 08
    uint32_t unk0C;                 // 0c
    uint32_t unk10;                 // 10
    uint32_t unk14;                 // 14
    uint64_t unk18;                 // 18
    float unk20;                    // 20
    float unk24;                    // 24
    float unk28;                    // 28
    float unk2C;                    // 2c
    uint64_t unk30;                 // 30
    uint32_t unk38;                 // 38
    uint32_t unk3C;                 // 3c
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    BSTArrayHeapAllocator unk68;    // 68
    BSTArrayBase unk78;             // 78
    uint32_t unk7C;                 // 7c
    uint32_t unk80;                 // 80
    uint32_t unk84;                 // 84
    float unk88;                    // 88
    float unk8C;                    // 8c
    uint64_t unk90;                 // 90
};

struct CombatPathWeightedMultiGoal : CombatSharedPath
{
    CombatPathDestinations destinations;  // 98
    CombatPathArray goals;                // b8
};

// Allocates and constructs a weighted multi-goal combat path.
CombatPathWeightedMultiGoal* BSTDerivedCreator_Create_CombatPathUtilities_10()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CombatPathWeightedMultiGoal* path = static_cast<CombatPathWeightedMultiGoal*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false));
    if (path)
    {
        CombatSharedPathT_CombatPath_ctor_void(path);
        CombatPathRequestWeightedMultiGoal_ctor_void(&path->destinations);
        path->goals.Construct();
        path->vtable = CombatPathT_vftable_123;
        return path;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_36

// @f4 0x14121e880
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_37 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatSharedPathT_CombatPath_ctor_void(char*);
void CombatPathRequestWeightedMultiGoal_ctor_void(char*);
void CombatPathDestinationRefs_ctor_void(char*);
extern char CombatPathT_vftable_129[];
extern char CombatPathT_vftable_130[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathUtilities_11()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false));
    if (result3 != 0) {
        CombatSharedPathT_CombatPath_ctor_void(result3);
        CombatPathRequestWeightedMultiGoal_ctor_void((result3 + 0xE8));
        CombatPathDestinationRefs_ctor_void((result3 + 0x98));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_129;
        *reinterpret_cast<char**>((result3 + 0x98)) = CombatPathT_vftable_130;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_37

// @f4 0x14121e920
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_38 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_68(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x148, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_68(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_38

// @f4 0x14121e970
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_39 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_69(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_69(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_39

// @f4 0x14121e9c0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_40 {
// BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>,
// CombatObjectBase>::Create  // src: PDB 1.10.155
// Allocates a combat path from the memory manager and constructs it in place.

extern unsigned char MemoryManager_Instance_cbuffer[]; // memory manager initialization buffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // memory manager initialization fence

void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* buffer, unsigned int size, int align, bool aligned); // MemoryManager::Allocate
void* CombatPathT_ctor_CombatPathUtilities_71(void* path);                                    // CombatPathT<...>::CombatPathT

void* BSTDerivedCreator_Create_CombatPathUtilities_12(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xC0, 0, false);
    if (result != nullptr)
        return CombatPathT_ctor_CombatPathUtilities_71(result);
    return result;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_40

// @f4 0x14121ea10
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_41 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_73(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_73(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_41

// @f4 0x14121ea60
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_42 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_75(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_75(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_42

// @f4 0x14121eab0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_43 {
struct Result1;

struct Member78_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x70];
	Member78_Result1 k78;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatPathT_vftable_174[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatCoveredPath_ctor_void(Result1*);
void CombatPathRequestFlyingAttack_ctor_void(void*);

Result1* BSTDerivedCreator_Create_CombatPathUtilities_13()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x88, 0, false));
	if (r1)
	{
	CombatCoveredPath_ctor_void(r1);
	CombatPathRequestFlyingAttack_ctor_void(&r1->k78);
	r1->pVtable = CombatPathT_vftable_174;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_43

// @f4 0x14121eb20
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_44 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatCoveredPath_ctor_void(char*);
void CombatPathRequestHover_ctor_void(char*);
extern char CombatPathT_vftable_170[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatPathUtilities_14()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x98, 0, false));
    if (result3 != 0) {
        CombatCoveredPath_ctor_void(result3);
        CombatPathRequestHover_ctor_void((result3 + 0x78));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_170;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_44

// @f4 0x14121eb90
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_45 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_81(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_81(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_45

// @f4 0x14121ec70
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_47 {
extern uint8_t CombatPathT_vftable_115[];
extern uint8_t CombatPathT_vftable_116[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatCoveredPath_ctor_void(uint64_t);
void CombatPathDestinationRefs_ctor_void(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathUtilities_15(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatCoveredPath_ctor_void((uint64_t)(destination1));
    destination1[0x19] = 0;
    CombatPathDestinationRefs_ctor_void((uint64_t)(destination1 + 0xf));
    *destination1 = (uint64_t)CombatPathT_vftable_115;
    destination1[0xf] = (uint64_t)CombatPathT_vftable_116;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_47

// @f4 0x14121ed00
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_48 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_86(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_86(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_48

// @f4 0x14121ed50
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_49 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_88(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_88(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_49

// @f4 0x14121eda0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_50 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_90(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_90(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_50

// @f4 0x14121edf0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_51 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_92(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_92(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_51

// @f4 0x14121ee40
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_52 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_94(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_94(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_52

// @f4 0x14121ee90
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_53 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_96(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_96(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_53

// @f4 0x14121eee0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_54 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class CombatCoveredPath;
class CombatPathRequestWeightedMultiGoal;
struct GoalArrayStorage;
struct GoalArrayCount;

void CombatCoveredPath_ctor_void(CombatCoveredPath* path) throw();
void CombatPathRequestWeightedMultiGoal_ctor_void(CombatPathRequestWeightedMultiGoal* request) throw();
void BSTArrayHeapAllocator_ctor(GoalArrayStorage* storage) throw();
void BSTArrayBase_ctor(GoalArrayCount* count) throw();

class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() throw() { CombatCoveredPath_ctor_void(this); }
    virtual ~CombatCoveredPath();

private:
    uint32_t references;
    uint8_t coveredPathState[0x6c];
};

class CombatPathRequestWeightedMultiGoal
{
public:
    CombatPathRequestWeightedMultiGoal() throw() { CombatPathRequestWeightedMultiGoal_ctor_void(this); }

private:
    void* goalSource;
    void* filter;
    void* searchContext;
    void* result;
};

struct GoalArrayStorage
{
    void* entries;
    uint32_t capacity;

    GoalArrayStorage() throw() { BSTArrayHeapAllocator_ctor(this); }
};

struct GoalArrayCount
{
    uint32_t count;

    GoalArrayCount() throw() { BSTArrayBase_ctor(this); }
};

class CombatPathDestinationLocations
{
    GoalArrayStorage storage;
    GoalArrayCount length;
};

template <class Request, class Destination>
struct CombatPathComponents
{
    Request request;
    Destination destination;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, private CombatPathComponents<Request, Destination>
{
public:
    CombatPathT() throw() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal,
                    CombatPathDestinationLocations> WeightedCoveredPath;

WeightedCoveredPath* BSTDerivedCreator_Create_CombatPathUtilities_16()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WeightedCoveredPath), 0, false);
    return memory ? new (memory) WeightedCoveredPath : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_54

// @f4 0x14121ef70
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_55 {
extern uint8_t CombatPathT_vftable_127[];
extern uint8_t CombatPathT_vftable_128[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatCoveredPath_ctor_void(uint64_t);
void CombatPathRequestWeightedMultiGoal_ctor_void(uint64_t);
void CombatPathDestinationRefs_ctor_void(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathUtilities_17(void)

{
  uint64_t *destination1;

  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  destination1 = (uint64_t *)MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0xe8),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    CombatCoveredPath_ctor_void((uint64_t)(destination1));
    CombatPathRequestWeightedMultiGoal_ctor_void((uint64_t)(destination1 + 0x19));
    CombatPathDestinationRefs_ctor_void((uint64_t)(destination1 + 0xf));
    *destination1 = (uint64_t)CombatPathT_vftable_127;
    destination1[0xf] = (uint64_t)CombatPathT_vftable_128;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_55

// @f4 0x14121f000
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_56 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_101(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_101(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_56

// @f4 0x14121f050
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_57 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathingRequest;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2;
class CombatPathingGoalPolicy {
    CombatPathingRequest* pRequest;
public:
    CombatPathingGoalPolicy() : pRequest(0) {}
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
    NiPoint3 Location;
    float fMinDistance;
public:
    CombatPathingGoalPolicyRetreat() : Location(NiPoint3_ZERO_2), fMinDistance(0) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> RetreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14121f050
CombatObjectBase* BSTDerivedCreator<RetreatPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RetreatPath), 0, false);
    return new (storage) RetreatPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_57

// @f4 0x14121f140
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_58 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_103(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_103(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_58

// @f4 0x14121f190
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_59 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_105(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x68, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_105(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_59

// @f4 0x14121f1e0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_60 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_107(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_107(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_60

// @f4 0x14121f230
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_61 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_109(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_109(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_61

// @f4 0x14121f280
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_62 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_111(void* memory);  // CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_111(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_62

// @f4 0x14121f2d0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_63 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_113(void* memory);  // CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_113(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_63

// @f4 0x14121f320
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_64 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_115(void* memory);  // CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_115(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_64

// @f4 0x14121f370
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_65 {
struct MemoryManager;

// A 0x98-byte object built in place by CombatPathT_ctor_CombatPathUtilities_117.
struct ManagedObject
{
    uint8_t contents[0x98];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

ManagedObject* CombatPathT_ctor_CombatPathUtilities_117(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateObject(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates and constructs a managed object; returns null when the allocation fails.
ManagedObject* BSTDerivedCreator_Create_CombatPathUtilities_18()
{
    void* memory = AllocateObject(sizeof(ManagedObject));
    return memory ? CombatPathT_ctor_CombatPathUtilities_117(memory) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_65

// @f4 0x14121f3c0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_66 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_119(void* memory);  // CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_119(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_66

// @f4 0x14121f410
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_67 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern long NiRefObject_ms_uiObjects;

// The engine heap, set up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: modding community (NiPoint3)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

// Four bounds that start at the lowest float.
struct CombatPathBounds {
    CombatPathBounds()
        : minX(-3.402823466e+38f), minY(-3.402823466e+38f), maxX(-3.402823466e+38f), maxY(-3.402823466e+38f)
    {
    }

    float minX;
    float minY;
    float maxX;
    float maxY;
};

extern NiPoint3 NiPoint3_ZERO_2;
extern float CombatPath_DEFAULT_RADIUS;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* block);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

// A counted reference to an engine object.  src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object)
    {
        if (object) {
            _InterlockedIncrement((long*)&object->refCount);
        }
    }

    T* object;
};

// A time that starts unset.
struct CombatPathTimer {
    CombatPathTimer() : seconds(CombatPath_DEFAULT_RADIUS) {}

    float seconds;
};

// The first block of a combat path; only its first word is set up front.
struct CombatPathHeader {
    CombatPathHeader() : count(0) {}

    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};

// src: RTTI (CombatPath)
class CombatPath : public NiRefObject {
public:
    CombatPath()
        : unk30(0), unk38(0), unk40(0), unk48(NiPoint3_ZERO_2)
    {
    }
    virtual ~CombatPath();

    CombatPathHeader unk10;
    CombatPathBounds unk20;
    uint64_t unk30;
    uint32_t unk38;
    uint64_t unk40;
    NiPoint3 unk48;
    NiPointer<NiRefObject> unk58;
    CombatPathTimer unk60;
};

class CombatPathRequestRotatePath;
class CombatPathDestinationLocation;

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>)
template <class Base, class Request, class Destination>
class CombatPathT : public Base {
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> RotateCombatPath;

RotateCombatPath* BSTDerivedCreator_Create_CombatPathUtilities_19()
{
    return new RotateCombatPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_67

// @f4 0x14121f4f0
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_68 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_122(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_122(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_68

// @f4 0x14121f540
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_69 {
// BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard,
// CombatPathDestinationLocation>, CombatObjectBase>::Create
// Virtual slot 1 of the creator the pack names from the executable's type
// information.  src: RTTI
//
// The created object is taken out of the memory manager's own block and built in
// place: the reference-counted root, then the path, then the specialised derived
// class.  A failed allocation yields nothing.

// Named by the creator's type: CombatObjectBase is the base it deals in, and the two
// arguments specialise the path.  Only the names are evidence here.
class CombatObjectBase;
class CombatPathRequestStandard;
class CombatPathDestinationLocation;

extern long NiRefObject_ms_uiObjects;  // live reference-counted objects

// Reference-counted root; every construction counts itself.
class NiRefObject
{
public:
    __forceinline NiRefObject()
    {
        referenceCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();

    uint32_t referenceCount;  // 0x08
};

// What the path's floats start at: data globals, so each one is read from memory
// rather than written as a literal of its own.
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

// The path's first words, built as an object of its own so its initialisation
// happens once the path answers as itself.  Only its first word is written while
// the object is built; the rest of the space is left as it was found.
class CombatPathHead
{
public:
    __forceinline CombatPathHead()
    {
        field10 = 0;
    }

    uint32_t field10;     // 0x00
    uint32_t gap04[3];    // 0x04  left alone while the object is built
};

// The path's four pattern words.  Nothing here says what the pattern means, only
// that these four are written first and all to the same value.
class CombatPathPattern
{
public:
    __forceinline CombatPathPattern()
    {
        field20[0] = 0xff7fffff;
        field20[1] = 0xff7fffff;
        field20[2] = 0xff7fffff;
        field20[3] = 0xff7fffff;
    }

    uint32_t field20[4];  // 0x00
};

// The path's cleared words, written after the pattern ones.
class CombatPathCleared
{
public:
    __forceinline CombatPathCleared()
    {
        field30 = 0;
        field38 = 0;
        field40 = 0;
    }

    uint64_t field30;     // 0x00
    uint32_t field38;     // 0x08
    uint64_t field40;     // 0x10  padded out to the floats
};

// The path's float fields and the space between them, read from the defaults the
// path starts with.  The last of them comes from elsewhere, so it is not part of
// the same set of reads.
class CombatPathFloats
{
public:
    __forceinline CombatPathFloats()
    {
        value48 = NiPoint3_ZERO_2;
        value4c = NiPoint3_ZERO_y;
        value50 = NiPoint3_ZERO_z;
        field58 = 0;
        value60 = CombatPath_DEFAULT_RADIUS;
    }

    float value48;        // 0x00
    float value4c;        // 0x04
    float value50;        // 0x08
    uint32_t gap0c;       // 0x0c
    uint64_t field58;     // 0x10
    float value60;        // 0x18
};

// The path being built: the reference-counted root, then the path's own fields in
// the groups the game initialises them in.
class CombatPath : public NiRefObject
{
public:
    __forceinline CombatPath()
        : NiRefObject()
    {
    }

    virtual ~CombatPath();

    CombatPathHead head;        // 0x10
    CombatPathPattern pattern;  // 0x20
    CombatPathCleared cleared;  // 0x30
    CombatPathFloats floats;    // 0x48
};

// The object this creator makes: a path specialised by a request and a destination.
template <class Path, class Request, class Destination>
class CombatPathT : public Path
{
public:
    __forceinline CombatPathT()
        : Path()
    {
    }

    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>
    SpecialisedPath;

extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern uint32_t MemoryManager_Instance_uiinitFence;       // its readiness state

// Brings the memory manager up, once, and marks that state ready.
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual ~BSTDerivedCreator();

    // The object is handed out as itself: nothing here converts it to the base the
    // creator names, so the pointer the block came back as is the pointer returned.
    virtual Derived* Create();
};

template <>
SpecialisedPath* BSTDerivedCreator<SpecialisedPath, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(SpecialisedPath), 0, false);

    SpecialisedPath* created;
    if (memory != 0) {
        created = new (memory) SpecialisedPath;
    } else {
        created = 0;
    }

    return created;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_69

// @f4 0x14121f620
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_70 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_125(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_125(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_70

// @f4 0x14121f670
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_71 {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathingRequestStandard;
template<class Request> class CombatPathRequest {
    NiPointer<Request> spRequest;
};
class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard> {};

extern float CombatPath_DEFAULT_RADIUS;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2;
class TESForm;
class BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
public:
    BGSWorldLocation() : Point(NiPoint3_ZERO_2), pSpace(0) {}
};
class CombatPathDestinationLocation {
    BGSWorldLocation Location;
    float fRadius;
public:
    CombatPathDestinationLocation() : fRadius(CombatPath_DEFAULT_RADIUS) {}
};
template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> StraightPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14121f670
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<StraightPath, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_71

// @f4 0x14121f750
namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_72 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_128(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_128(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathUtilities_72
