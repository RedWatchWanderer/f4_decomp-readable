// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140f0d1d0
namespace ns_ProcessLists_UpdateActorAnimScenegraph {
// src: PC_PDB_2019 0x140f0d1d0

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiAVObject : public NiRefObject
{
public:
};

extern float appTimer_fDelta;
class AIProcess
{
public:
	void CheckForExpiredDetectionEvent();
	void CalculateLightValue(class Actor* apActor, bool abFlag);
	void ResolveEquipmentQueue(class Actor* apActor);
};

class hknpBSWorld
{
public:
	static void DeferPhysicsCommands(bool abDefer);
};

class Actor
{
public:
	virtual void vf000();
	virtual void vf001();
	virtual void vf002();
	virtual void vf003();
	virtual void vf004();
	virtual void vf005();
	virtual void vf006();
	virtual void vf007();
	virtual void vf008();
	virtual void vf009();
	virtual void vf010();
	virtual void vf011();
	virtual void vf012();
	virtual void vf013();
	virtual void vf014();
	virtual void vf015();
	virtual void vf016();
	virtual void vf017();
	virtual void vf018();
	virtual void vf019();
	virtual void vf020();
	virtual void vf021();
	virtual void vf022();
	virtual void vf023();
	virtual void vf024();
	virtual void vf025();
	virtual void vf026();
	virtual void vf027();
	virtual void vf028();
	virtual void vf029();
	virtual void vf030();
	virtual void vf031();
	virtual void vf032();
	virtual void vf033();
	virtual void vf034();
	virtual void vf035();
	virtual void vf036();
	virtual void vf037();
	virtual void vf038();
	virtual void vf039();
	virtual void vf040();
	virtual void vf041();
	virtual void vf042();
	virtual void vf043();
	virtual void vf044();
	virtual void vf045();
	virtual void vf046();
	virtual void vf047();
	virtual void vf048();
	virtual void vf049();
	virtual void vf050();
	virtual void vf051();
	virtual void vf052();
	virtual void vf053();
	virtual void vf054();
	virtual void vf055();
	virtual void vf056();
	virtual void vf057();
	virtual void vf058();
	virtual void vf059();
	virtual void vf060();
	virtual void vf061();
	virtual void vf062();
	virtual void vf063();
	virtual void vf064();
	virtual void vf065();
	virtual void vf066();
	virtual void vf067();
	virtual void vf068();
	virtual void vf069();
	virtual void vf070();
	virtual void vf071();
	virtual void vf072();
	virtual void vf073();
	virtual void vf074();
	virtual void vf075();
	virtual void vf076();
	virtual void vf077();
	virtual void vf078();
	virtual void vf079();
	virtual void vf080();
	virtual void vf081();
	virtual void vf082();
	virtual void vf083();
	virtual void vf084();
	virtual void vf085();
	virtual void vf086();
	virtual void vf087();
	virtual void vf088();
	virtual void vf089();
	virtual void vf090();
	virtual void vf091();
	virtual void vf092();
	virtual void vf093();
	virtual void vf094();
	virtual void vf095();
	virtual void vf096();
	virtual void vf097();
	virtual void vf098();
	virtual void vf099();
	virtual void vf100();
	virtual void vf101();
	virtual void vf102();
	virtual void vf103();
	virtual void vf104();
	virtual void vf105();
	virtual void vf106();
	virtual void vf107();
	virtual void vf108();
	virtual void vf109();
	virtual void vf110();
	virtual void vf111();
	virtual void vf112();
	virtual void vf113();
	virtual void vf114();
	virtual void vf115();
	virtual void vf116();
	virtual void vf117();
	virtual void vf118();
	virtual void vf119();
	virtual void vf120();
	virtual void vf121();
	virtual void vf122();
	virtual void vf123();
	virtual void vf124();
	virtual void vf125();
	virtual void vf126();
	virtual void vf127();
	virtual void vf128();
	virtual void vf129();
	virtual void vf130();
	virtual void vf131();
	virtual void vf132();
	virtual void vf133();
	virtual void vf134();
	virtual void vf135();
	virtual void vf136();
	virtual void vf137();
	virtual void vf138();
	virtual void vf139();
	virtual NiAVObject* Get3D();
	virtual void vf141();
	virtual void vf142();
	virtual void vf143();
	virtual void vf144();
	virtual void vf145();
	virtual void vf146();
	virtual void vf147();
	virtual void vf148();
	virtual void vf149();
	virtual void vf150();
	virtual void vf151();
	virtual void vf152();
	virtual void vf153();
	virtual void vf154();
	virtual void vf155();
	virtual void vf156();
	virtual void vf157();
	virtual void vf158();
	virtual void vf159();
	virtual void vf160();
	virtual void vf161();
	virtual void vf162();
	virtual void vf163();
	virtual void vf164();
	virtual void vf165();
	virtual void vf166();
	virtual void vf167();
	virtual void vf168();
	virtual void vf169();
	virtual void vf170();
	virtual void vf171();
	virtual void vf172();
	virtual void vf173();
	virtual void vf174();
	virtual void vf175();
	virtual void vf176();
	virtual void vf177();
	virtual void vf178();
	virtual void vf179();
	virtual void vf180();
	virtual void vf181();
	virtual void vf182();
	virtual void vf183();
	virtual void vf184();
	virtual void vf185();
	virtual void vf186();
	virtual void vf187();
	virtual void vf188();
	virtual void vf189();
	virtual void vf190();
	virtual void vf191();
	virtual void vf192();
	virtual void vf193();
	virtual void vf194();
	virtual void vf195();
	virtual void vf196();
	virtual void vf197();
	virtual void vf198();
	virtual void vf199();
	virtual void vf200();
	virtual void vf201();
	virtual void vf202();
	virtual void vf203();
	virtual void vf204();
	virtual void vf205();
	virtual void vf206();
	virtual void vf207();
	virtual void vf208();
	virtual void vf209();
	virtual void vf210();
	virtual void vf211();
	virtual void UpdateNonRenderSafe(float afDelta);
	bool UpdateQueuedScenegraph();
	bool IsDeleted() const { return (formFlags >> 21) & 1; }
	unsigned int unk08;
	unsigned int unk0c;
	unsigned int formFlags;  // 10
	unsigned int unk14;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1a0;
	unsigned long long unk1a8;
	unsigned long long unk1b0;
	unsigned long long unk1b8;
	unsigned long long unk1c0;
	unsigned long long unk1c8;
	unsigned long long unk1d0;
	unsigned long long unk1d8;
	unsigned long long unk1e0;
	unsigned long long unk1e8;
	unsigned long long unk1f0;
	unsigned long long unk1f8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2a0;
	unsigned long long unk2a8;
	unsigned long long unk2b0;
	unsigned long long unk2b8;
	unsigned long long unk2c0;
	unsigned long long unk2c8;
	unsigned long long unk2d0;
	unsigned long long unk2d8;
	unsigned long long unk2e0;
	unsigned long long unk2e8;
	unsigned long long unk2f0;
	unsigned long long unk2f8;
	AIProcess* currentProcess;  // 300
};

template<class T> class NiPointer
{
public:
	T* m_pObject;
};

bool TestVisibility(NiAVObject* apObject);

class ProcessLists
{
public:
	static void UpdateActorAnimScenegraph(const NiPointer<Actor>& aspActor);
};

void ProcessLists::UpdateActorAnimScenegraph(const NiPointer<Actor>& aspActor)
{
	if (aspActor.m_pObject && !aspActor.m_pObject->IsDeleted()) {
		NiAVObject* sp3D = aspActor.m_pObject->Get3D();
		if (sp3D)
			sp3D->IncRefCount();
		bool bVisible = TestVisibility(sp3D);
		AIProcess* pProcess = aspActor.m_pObject->currentProcess;
		if (pProcess) {
			pProcess->CheckForExpiredDetectionEvent();
			aspActor.m_pObject->UpdateNonRenderSafe(appTimer_fDelta);
			if (pProcess != aspActor.m_pObject->currentProcess)
				pProcess = aspActor.m_pObject->currentProcess;
			else if (bVisible)
				pProcess->CalculateLightValue(aspActor.m_pObject, false);
			pProcess->ResolveEquipmentQueue(aspActor.m_pObject);
			hknpBSWorld::DeferPhysicsCommands(true);
			aspActor.m_pObject->UpdateQueuedScenegraph();
			hknpBSWorld::DeferPhysicsCommands(false);
		}
		if (sp3D)
			sp3D->DecRefCount();
	}
}
}   // namespace ns_ProcessLists_UpdateActorAnimScenegraph
