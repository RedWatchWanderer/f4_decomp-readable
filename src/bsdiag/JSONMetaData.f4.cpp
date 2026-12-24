// Functions of bsdiag/JSONMetaData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14296fbd0
namespace ns_BGSJSONUtil_AddSliderData {
// BGSJSONUtil::AddSliderData
// src: PDB 1.10.155 0x14296fbd0

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    Value(ValueType type = nullValue);
    Value(double value);
    Value(unsigned int value);
    Value(const Value& other);
    ~Value();
    Value& operator=(Value other);
    Value& operator[](const char* key);

private:
    uint64_t m_storage[5];   // 0x28 bytes: the engine's Json::Value
};
}  // namespace Json

extern const char* MIN_JSON_NAME;
extern const char* MAX_JSON_NAME;
extern const char* SLIDER_JSON_NAME;
extern const char* PRECISION_JSON_NAME;

Json::Value& BGSJSONUtil_AddSliderData(Json::Value& parent, float value, float min, unsigned int id) {
    Json::Value slider;
    slider[MIN_JSON_NAME] = (double)value;
    slider[MAX_JSON_NAME] = (double)min;
    slider[PRECISION_JSON_NAME] = id;
    parent[SLIDER_JSON_NAME] = slider;
    return parent;
}
}   // namespace ns_BGSJSONUtil_AddSliderData
