// Scaleform::File: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountBase_Scaleform_File_2.h"
#include "types/Scaleform_FileConstants.h"



namespace Scaleform {
class File : public Scaleform::RefCountBase<Scaleform::File,2>, public Scaleform::FileConstants
{
public:
    // virtual functions of this class in vftable order
    virtual ~File();
    virtual const char * GetFilePath() = 0;
    virtual bool IsValid() = 0;
    virtual bool IsWritable() = 0;
    virtual int Tell() = 0;
    virtual __int64 LTell() = 0;
    virtual int GetLength() = 0;
    virtual __int64 LGetLength() = 0;
    virtual int GetErrorCode() = 0;
    virtual int Write(const unsigned char *, int) = 0;
    virtual int Read(unsigned char *, int) = 0;
    virtual int SkipBytes(int) = 0;
    virtual int BytesAvailable() = 0;
    virtual bool Flush() = 0;
    virtual int Seek(int, int) = 0;
    virtual __int64 LSeek(__int64, int) = 0;
    virtual int SeekToBegin();
    virtual bool ChangeSize(int) = 0;
    virtual int CopyFromStream(Scaleform::File *, int) = 0;
    virtual bool Close() = 0;
    File();
    bool IsEOF();
    int SeekToEnd();
    int Skip(int);
    unsigned __int64 PRead64();
private:
    unsigned long PRead32();
    unsigned short PRead16();
    unsigned char PRead8();
public:
    void PWrite64(unsigned __int64);
private:
    void PWrite32(unsigned long);
    void PWrite16(unsigned short);
    void PWrite8(unsigned char);
public:
    void WriteUByte(unsigned char);
    void WriteSByte(char);
    void WriteUInt8(unsigned char);
    void WriteSInt8(char);
    void WriteUInt16(unsigned short);
    void WriteSInt16(short);
    void WriteUInt32(unsigned long);
    void WriteSInt32(long);
    void WriteUInt64(unsigned __int64);
    void WriteSInt64(__int64);
    void WriteFloat(float);
    void WriteDouble(double);
    void WriteUByteBE(unsigned char);
    void WriteSByteBE(char);
    void WriteUInt8BE(unsigned short);
    void WriteSInt8BE(short);
    void WriteUInt16BE(unsigned short);
    void WriteSInt16BE(unsigned short);
    void WriteUInt32BE(unsigned long);
    void WriteSInt32BE(unsigned long);
    void WriteUInt64BE(unsigned __int64);
    void WriteSInt64BE(unsigned __int64);
    void WriteFloatBE(float);
    void WriteDoubleBE(double);
    unsigned char ReadUByte();
    char ReadSByte();
    unsigned char ReadUInt8();
    char ReadSInt8();
    unsigned short ReadUInt16();
    short ReadSInt16();
    unsigned long ReadUInt32();
    long ReadSInt32();
    unsigned __int64 ReadUInt64();
    __int64 ReadSInt64();
    float ReadFloat();
    double ReadDouble();
    unsigned char ReadUByteBE();
    char ReadSByteBE();
    unsigned char ReadUInt8BE();
    char ReadSInt8BE();
    unsigned short ReadUInt16BE();
    short ReadSInt16BE();
    unsigned long ReadUInt32BE();
    long ReadSInt32BE();
    unsigned __int64 ReadUInt64BE();
    __int64 ReadSInt64BE();
    float ReadFloatBE();
    double ReadDoubleBE();
};   // size 0x10
}

static_assert(sizeof(Scaleform::File) == 0x10, "sizeof(Scaleform::File)");
