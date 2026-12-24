// Functions of Havok/physics/physics/collide/shape/hknpShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1414d93f0
namespace ns_hknpShape_getShapeKeys {
extern int hkError_messageError(int id, const char* description, const char* file, int line);
extern void hkErrStream_ctor(void* stream, void* buf, int bufSize);
extern void hkErrStream_dtor(void* stream);
extern void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);

struct hkErrStream {
    uint8_t data[0x20];
    hkErrStream(void* buf, int bufSize) {
        hkErrStream_ctor(this, buf, bufSize);
    }
    ~hkErrStream() {
        hkErrStream_dtor(this);
    }
    hkErrStream& operator<<(const char* text) {
        hkOstream_operator_shl_hkOStream_2(this, text);
        return *this;
    }
};

struct hknpShape {
    struct GetShapeKeysConfig {};
    // src: PC_PDB_2019 0x1414d93f0
    virtual int getShapeKeys(
        unsigned int* shapeKeysOut,
        int capacity,
        unsigned int previousKey,
        const GetShapeKeysConfig& config) const;
};

int hknpShape::getShapeKeys(
    unsigned int* shapeKeysOut,
    int capacity,
    unsigned int previousKey,
    const GetShapeKeysConfig& config) const {
    (void)shapeKeysOut;
    (void)previousKey;
    (void)config;
    char buf[512];
    hkErrStream stream(buf, sizeof(buf));
    stream << "Not implemented";
    if (hkError_messageError(static_cast<int>(0xafb26dedu), buf, "Collide\\Shape\\hknpShape.cpp", 0x7a)) {
        __debugbreak();
    }
    return capacity;
}
}   // namespace ns_hknpShape_getShapeKeys

// @f4 0x1414d9460
namespace ns_hknpShape_getLeafShapes {
// src: PC_PDB_2019 0x1414d9460

struct hknpShapeCollector;

class hkOstream
{
public:
	virtual ~hkOstream();
	hkOstream& operator<<(const char* str);
};

class hkErrStream : public hkOstream
{
public:
	hkErrStream(void* buf, int bufSize);
	virtual ~hkErrStream();

	void* m_buf;
	int m_bufSize;
	int m_pad;
	void* m_reserved;
};

struct hkError
{
	static int messageError(int msgId, const char* description, const char* file, int line);
};

class hknpShape
{
public:
	virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
};

int hknpShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
	char assertBuf[512];
	hkErrStream ostr(assertBuf, 512);
	ostr << "Not implemented";
	if (hkError::messageError(0x1d729a31, assertBuf, "Collide\\Shape\\hknpShape.cpp", 128))
	{
		__debugbreak();
	}
	return 0;
}
}   // namespace ns_hknpShape_getLeafShapes
