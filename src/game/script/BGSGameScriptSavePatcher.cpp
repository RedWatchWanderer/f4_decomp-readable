// Functions of game/script/BGSGameScriptSavePatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141353a70
namespace ns_GameScript_SavePatcher_dtor {
struct DispatchObject { const void* dispatch; };
extern const char GameScript_SavePatcher_vftable[];
void BSScript_ISavePatcherInterface_dtor(DispatchObject* self);

void GameScript_SavePatcher_dtor(DispatchObject* self)
{
    self->dispatch = GameScript_SavePatcher_vftable;
    BSScript_ISavePatcherInterface_dtor(self);
}
}   // namespace ns_GameScript_SavePatcher_dtor

// @f4 0x141353a90
namespace ns_GameScript_SavePatcher_PatchStackFrame {
// Does nothing (an empty override or callback).
void GameScript_SavePatcher_PatchStackFrame()
{
}
}   // namespace ns_GameScript_SavePatcher_PatchStackFrame

// @f4 0x141353aa0
namespace ns_GameScript_SavePatcher_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSScript_ISavePatcherInterface_dtor(void* object);

namespace GameScript
{
// src: RTTI (GameScript::SavePatcher, vtable slot 0 is its scalar deleting destructor)
	class SavePatcher
	{
	public:
		virtual ~SavePatcher() { BSScript_ISavePatcherInterface_dtor(this); }

		void* GameScript_SavePatcher_scalar_deleting_dtor(unsigned int flags);
	};

	void* SavePatcher::GameScript_SavePatcher_scalar_deleting_dtor(unsigned int flags)
	{
		this->SavePatcher::~SavePatcher();
		if (flags & 1) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
		}
		return this;
	}
}
}   // namespace ns_GameScript_SavePatcher_scalar_deleting_dtor

// @f4 0x142ad43d0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptSavePatcher;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptSavePatcher, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher

// @f4 0x142ad4400
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptSavePatcher[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptSavePatcher, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher

// @f4 0x142ad4430
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptSavePatcher;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptSavePatcher, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher

// @f4 0x142ad4460
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptSavePatcher;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptSavePatcher, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher

// @f4 0x142ad4490
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher

// @f4 0x142bf79a0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptSavePatcher;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptSavePatcher

// @f4 0x142bf79b0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptSavePatcher;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptSavePatcher

// @f4 0x142bf79c0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptSavePatcher;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptSavePatcher

// @f4 0x142bf79d0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptSavePatcher;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptSavePatcher

// @f4 0x142bf79e0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptSavePatcher
