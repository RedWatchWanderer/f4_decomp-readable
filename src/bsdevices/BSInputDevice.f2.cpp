// Functions of bsdevices/BSInputDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b30200
namespace ns_BSInputDevice_CreateButtonEvent_int_float_float_float {
enum INPUT_DEVICE : int;

class BSInputEventQueue {
public:
    void AddButtonEvent(INPUT_DEVICE device, int deviceIndex, int button, float value, float heldDownSecs);
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int previousCRC);
}

extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_120;

class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int button, float deltaSecs, float previousValue, float value);

private:
    struct InputButton {
        const void* name;
        float heldDownSecs;
    };

    struct ButtonEntry {
        unsigned int key;
        InputButton* value;
        ButtonEntry* next;
    };

    bool FindButton(int button, InputButton*& result) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, button, 0);

        ButtonEntry* entry = 0;
        if (entries) {
            ButtonEntry* bucket = entries + (hash & (capacity - 1));
            if (bucket && bucket->next) {
                do {
                    if (bucket->key == static_cast<unsigned int>(button)) {
                        entry = bucket;
                        break;
                    }
                    bucket = bucket->next;
                } while (bucket && bucket != endEntry);
            }
        }
        const bool found = entry != 0;
        if (found) {
            result = entry->value;
        }
        return found;
    }

    INPUT_DEVICE device;
    int deviceIndex;
    char buttonMapState[0xc];
    unsigned int capacity;
    char buttonMapCounts[8];
    ButtonEntry* endEntry;
    char buttonMapAllocator[8];
    ButtonEntry* entries;
};

// src: PC_PDB_2019 0x141b30200
void BSInputDevice::CreateButtonEvent(int button, float deltaSecs, float previousValue, float value)
{
    if (previousValue != 0.0f || value != 0.0f) {
        float heldDownSecs = 0.0f;
        InputButton* inputButton;
        if (FindButton(button, inputButton) && previousValue != 0.0f) {
            if (value != 0.0f) {
                heldDownSecs = deltaSecs + inputButton->heldDownSecs;
                inputButton->heldDownSecs = heldDownSecs;
            } else {
                heldDownSecs = inputButton->heldDownSecs;
                inputButton->heldDownSecs = 0.0f;
            }
        }
        BSTSingletonSDMBase_pinstanceS_120->AddButtonEvent(device, deviceIndex, button, value, heldDownSecs);
    }
}
}   // namespace ns_BSInputDevice_CreateButtonEvent_int_float_float_float
