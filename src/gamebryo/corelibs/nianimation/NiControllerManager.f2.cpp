// Functions of gamebryo/corelibs/nianimation/NiControllerManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c0f030
namespace ns_NiControllerManager_SetSumWeight {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* crc, const void* value, uint32_t seed);

// A node the map holds; the class is not identified yet.
struct Unknown_Node {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float weight;
};

// A map key: the address of a pooled string.
struct Unknown_Key {
    const char* data;
};

// One slot of the map.
struct Unknown_Entry {
    const char* key;
    Unknown_Node* value;
    Unknown_Entry* next;
};

// A hash map from pooled strings to nodes.  src: modding community (BSTScatterTable layout)
struct Unknown_Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;

    bool Find(const Unknown_Key& key, Unknown_Node*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key.data, 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != nullptr;
        if (result) {
            value = found->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    Unknown_Map nodes;

    bool NiControllerManager_SetSumWeight(const Unknown_Key& first, const Unknown_Key& second, float weight);
};

// Splits a weight between two named nodes: the first gets weight, the second the rest of 1, neither below zero.
bool Unknown::NiControllerManager_SetSumWeight(const Unknown_Key& first, const Unknown_Key& second, float weight)
{
    Unknown_Node* firstNode;
    Unknown_Node* secondNode;
    if (nodes.Find(first, firstNode) && nodes.Find(second, secondNode)) {
        firstNode->weight = weight;
        if (firstNode->weight < 0.0f) {
            firstNode->weight = 0.0f;
        }
        secondNode->weight = 1.0f - weight;
        if (secondNode->weight < 0.0f) {
            secondNode->weight = 0.0f;
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiControllerManager_SetSumWeight

// @f4 0x141c11720
namespace ns_NiBlendAccumTransformInterpolator_SetAccumulatedTransform {
extern "C" float real_ff7fffff;

// The source values.  src: reasoned name
struct SourceValues
{
    float m_fField00;
    float m_fField04;
    float m_fField08;
    float m_fField0c;
    float m_fField10;
    float m_fField14;
    float m_fField18;
    float m_fField1c;
};

// The destination values.  src: reasoned name
struct DestValues
{
    uint8_t m_auGap00[0x48];
    float m_fField48;  // 0x48
    float m_fField4c;  // 0x4c
    float m_fField50;  // 0x50
    float m_fField54;  // 0x54
    float m_fField58;  // 0x58
    float m_fField5c;  // 0x5c
    float m_fField60;  // 0x60
    float m_fField64;  // 0x64
    uint8_t m_auGap68[8];
    volatile uint8_t m_uField70; // 0x70
};

// src: reasoned name — copies the set values, skipping the unset sentinel.
void NiBlendAccumTransformInterpolator_SetAccumulatedTransform(DestValues* self, SourceValues* source)
{
    float value0 = source->m_fField00;
    float sentinel = real_ff7fffff;
    if (value0 != sentinel)
    {
        self->m_fField48 = value0;
        self->m_fField4c = source->m_fField04;
        self->m_fField50 = source->m_fField08;
    }

    if (source->m_fField10 != sentinel)
    {
        self->m_fField54 = source->m_fField0c;
        self->m_fField58 = source->m_fField10;
        self->m_fField5c = source->m_fField14;
        self->m_fField60 = source->m_fField18;
    }

    if (source->m_fField1c != sentinel)
        self->m_fField64 = source->m_fField1c;

    self->m_uField70 = 1;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_SetAccumulatedTransform

// @f4 0x142af0790
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiControllerManager {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiControllerManager;

void init_ISQRT_ADDITIVE_CONSTANT_NiControllerManager()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiControllerManager = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiControllerManager

// @f4 0x142af07b0
namespace ns_init_ISQRT_FACTOR_NiControllerManager {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiControllerManager;

void init_ISQRT_FACTOR_NiControllerManager()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiControllerManager = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiControllerManager
