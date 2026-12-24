#include "f4_common.h"

class BSInputEnableManager;
class ControlMap;
class DialogueMenu;
class PlayerCamera;
class PlayerControls;
class UI;
namespace UserEvents {
enum INPUT_CONTEXT_ID {};
enum SENDER_ID {};
}
class BSInputEnableManager {
    friend class ::DialogueMenu;
private:
    void EnableUserEvent(unsigned int, unsigned int, bool, ::UserEvents::SENDER_ID);
};
class ControlMap {
public:
    void PushInputContext(::UserEvents::INPUT_CONTEXT_ID);
    bool PopInputContext(::UserEvents::INPUT_CONTEXT_ID);
};
class DialogueMenu {
protected:
    void UpdateInputContext();
};
class PlayerCamera {
    friend class ::DialogueMenu;
private:
    bool QCameraEquals(unsigned int) const;
};
class PlayerControls {
public:
    void SetupHeldStatesForForceRelease();
    void ForceReleaseHeldStateHandlers();
};
class UI {
public:
    void RefreshCursor();
};

extern char bUseDialogueCursor_uValue_str;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_6;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_20;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_26;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_84;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_85;
extern uint64_t BSTSingletonSDMBase_pinstanceS_116;

char BSInputDeviceManager_QUsingGamepad(uint64_t);

// src: PC_PDB_2019 0x14126be00
void DialogueMenu::UpdateInputContext()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    char v2;
    uint32_t IVar3;

    if (self[0x164] == (uint8_t)0x0) {
        v1 = ((::PlayerCamera *)(BSTSingletonSDMBase_pinstanceS_6))->QCameraEquals(0xc);
        if (v1) goto LAB_14126be30;
        IVar3 = 0x22;
    }
    else {
LAB_14126be30:
        IVar3 = 0xf;
    }
    if (IVar3 != *(uint32_t *)(self + 0x160)) {
        ((::ControlMap *)(BSTSingletonSDMBase_pinstanceS_84))->PopInputContext((::UserEvents::INPUT_CONTEXT_ID)(*(uint32_t *)(self + 0x160)));
        ((::ControlMap *)(BSTSingletonSDMBase_pinstanceS_84))->PushInputContext((::UserEvents::INPUT_CONTEXT_ID)(IVar3));
        *(uint32_t *)(self + 0x160) = IVar3;
        if (*(uint32_t **)(self + 0x158) != (uint32_t *)0x0) {
            ((::BSInputEnableManager *)(BSTSingletonSDMBase_pinstanceS_20))->EnableUserEvent(**(uint32_t **)(self + 0x158), 0x940, IVar3 != 0xf, (::UserEvents::SENDER_ID)(2));
        }
        if (IVar3 == 0xf) {
            ((::PlayerControls *)(BSTSingletonSDMBase_pinstanceS_85))->SetupHeldStatesForForceRelease();
            ((::PlayerControls *)(BSTSingletonSDMBase_pinstanceS_85))->ForceReleaseHeldStateHandlers();
        }
    }
    if (self[0x165] != (uint8_t)0x0) {
        v2 = BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116);
        if ((v2 == '\0') && (bUseDialogueCursor_uValue_str != '\0')) {
            *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x58) | 4;
            goto LAB_14126bed6;
        }
    }
    *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x58) & 0xfffffffb;
LAB_14126bed6:
    ((::UI *)(BSTSingletonSDMBase_pinstanceS_26))->RefreshCursor();
    return;
}
