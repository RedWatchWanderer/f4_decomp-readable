// Functions of bsdevices/BSInputDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BSInputEventQueue.h"

// @f4 0x141b30200  bsdevices/BSInputDevice.cpp:205
enum INPUT_DEVICE : int;


namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int previousCRC);
}

extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int button, float deltaSecs, float previousValue, float value);

private:
    struct InputButton {
        const void* strName;
        float fHeldDownSecs;
    };

    struct ButtonEntry {
        unsigned int Key;
        InputButton* Value;
        ButtonEntry* pNext;
    };

    bool FindButton(int button, InputButton*& result) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, button, 0);

        ButtonEntry* entry = 0;
        if (DeviceButtons_pTable) {
            ButtonEntry* bucket = DeviceButtons_pTable + (hash & (DeviceButtons_uiSize - 1));
            if (bucket && bucket->pNext) {
                do {
                    if (bucket->Key == static_cast<unsigned int>(button)) {
                        entry = bucket;
                        break;
                    }
                    bucket = bucket->pNext;
                } while (bucket && bucket != DeviceButtons_pTerminator);
            }
        }
        const bool found = entry != 0;
        if (found) {
            result = entry->Value;
        }
        return found;
    }

    INPUT_DEVICE eDeviceType;
    int _DeviceID;
    char buttonMapState[0xc];
    unsigned int DeviceButtons_uiSize;
    char buttonMapCounts[8];
    ButtonEntry* DeviceButtons_pTerminator;
    char buttonMapAllocator[8];
    ButtonEntry* DeviceButtons_pTable;
};

// src: PC_PDB_2019 0x141b30200
void BSInputDevice::CreateButtonEvent(int aiButtonID, float afDelta, float afPrevValue, float afCurrValue)
{
    if (afPrevValue != 0.0f || afCurrValue != 0.0f) {
        float heldDownSecs = 0.0f;
        InputButton* pbutton;
        if (FindButton(aiButtonID, pbutton) && afPrevValue != 0.0f) {
            if (afCurrValue != 0.0f) {
                heldDownSecs = afDelta + pbutton->fHeldDownSecs;
                pbutton->fHeldDownSecs = heldDownSecs;
            } else {
                heldDownSecs = pbutton->fHeldDownSecs;
                pbutton->fHeldDownSecs = 0.0f;
            }
        }
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddButtonEvent(eDeviceType, _DeviceID, aiButtonID, afCurrValue, heldDownSecs);
    }
}
