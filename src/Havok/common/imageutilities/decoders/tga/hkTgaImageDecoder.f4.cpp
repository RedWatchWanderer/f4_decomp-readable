// Functions of Havok/common/imageutilities/decoders/tga/hkTgaImageDecoder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142037d60
namespace ns_hkTgaImageDecoder_load {
class hkIstream {
public:
    hkBool isOk() const;
    int read(void* buffer, int size);
};

class hkImage : public hkReferencedObject {
public:
    enum DataType { TYPE_UINT8 };
    enum UsageType { USAGE_COLOR_R, USAGE_COLOR_G, USAGE_COLOR_B, USAGE_COLOR_A };
    struct ChannelInfo {
        unsigned m_offset, m_pitch;
        unsigned short m_elementStride;
        hkEnum<DataType, unsigned char> m_dataType;
        hkEnum<UsageType, unsigned char> m_usage;
        __forceinline void set(int offset, int pitch, int stride, DataType type, UsageType usage) {
            m_offset = offset;
            m_pitch = pitch;
            m_elementStride = static_cast<unsigned short>(stride);
            m_dataType = type;
            m_usage = usage;
        }
    };
    struct Descriptor {
        unsigned m_imageWidth, m_imageHeight;
        hkArray<ChannelInfo> m_channelInfos;
        Descriptor();
        int getNumBitsPerPixel() const;
    };
    static hkImage* createImage(const Descriptor&);
    virtual void getDescriptor(Descriptor&) const = 0;
    virtual void* accessData() = 0;
};

namespace hkTgaDecoderImpl {
// @f4-second-body 0x142038260
void flipY(unsigned char*& data, hkImage::Descriptor& textureInfo) {
    if (data) {
        int pitch = (textureInfo.getNumBitsPerPixel() / 8) * textureInfo.m_imageWidth;
        hkArray<unsigned char> buffer(pitch);
        unsigned height = textureInfo.m_imageHeight;
        unsigned char* top = data;
        int halfHeight = height / 2;
        unsigned char* bottom = data + (height - 2) * pitch;
        for (int i = 0; i < halfHeight; ++i) {
            hkString::memCpy(buffer.begin(), bottom, pitch);
            hkString::memCpy(bottom, top, pitch);
            hkString::memCpy(top, buffer.begin(), pitch);
            bottom -= pitch;
            top += pitch;
        }
    }
}
}

struct TgaHeader {
    unsigned char idLength, colorMapType, imageType;
    unsigned char colorMapSpec[5];
    unsigned short xOrigin, yOrigin, width, height;
    unsigned char pixelDepth, descriptor;
};
class hkTgaImageDecoder {
public:
    static hkImage* load(hkIstream& stream);
};

// src: PC_PDB_2019 0x142037d60
hkImage* hkTgaImageDecoder::load(hkIstream& stream) {
    if (!stream.isOk()) return 0;
    TgaHeader header;
    stream.read(&header, sizeof(header));
    if (header.colorMapType || (header.imageType != 2 && header.imageType != 10)) return 0;
    if (header.idLength) {
        char imageId[256];
        stream.read(imageId, header.idLength);
    }

    hkImage::Descriptor descriptor;
    descriptor.m_imageWidth = header.width;
    descriptor.m_imageHeight = header.height;
    bool hasAlpha = header.pixelDepth == 32;
    int stride = header.pixelDepth / 8;
    int pitch = stride * descriptor.m_imageWidth;
    descriptor.m_channelInfos.expandOne().set(0, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_R);
    descriptor.m_channelInfos.expandOne().set(1, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_G);
    descriptor.m_channelInfos.expandOne().set(2, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_B);
    if (hasAlpha) descriptor.m_channelInfos.expandOne().set(3, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_A);

    hkImage* image = hkImage::createImage(descriptor);
    unsigned char* data = static_cast<unsigned char*>(image->accessData());
    int offset = 0;
    unsigned char bgr[3];
    for (unsigned row = 0; row < descriptor.m_imageHeight; ++row) {
        for (unsigned column = 0; column < descriptor.m_imageWidth;) {
            if (header.imageType == 10) {
                unsigned char packet;
                stream.read(&packet, 1);
                unsigned short count = (packet & 127) + 1;
                if (packet & 128) {
                    stream.read(bgr, 3);
                    unsigned char alpha = 0;
                    if (hasAlpha) stream.read(&alpha, 1);
                    while (count--) {
                        data[offset++] = bgr[2];
                        data[offset++] = bgr[1];
                        data[offset++] = bgr[0];
                        if (hasAlpha) data[offset++] = alpha;
                        ++column;
                    }
                } else {
                    while (count--) {
                        stream.read(bgr, 3);
                        data[offset++] = bgr[2];
                        data[offset++] = bgr[1];
                        data[offset++] = bgr[0];
                        if (hasAlpha) {
                            unsigned char alpha;
                            stream.read(&alpha, 1);
                            data[offset++] = alpha;
                        }
                        ++column;
                    }
                }
            } else {
                stream.read(bgr, 3);
                data[offset++] = bgr[2];
                data[offset++] = bgr[1];
                data[offset++] = bgr[0];
                if (hasAlpha) {
                    unsigned char alpha;
                    stream.read(&alpha, 1);
                    data[offset++] = alpha;
                }
                ++column;
            }
        }
    }
    if (header.descriptor & 32) hkTgaDecoderImpl::flipY(data, descriptor);
    return image;
}
}   // namespace ns_hkTgaImageDecoder_load
