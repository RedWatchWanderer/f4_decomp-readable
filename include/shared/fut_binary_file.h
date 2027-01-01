#pragma once
// A file of FaceGen: an id of eight characters, a header and blocks of data
// (src: PC_PDB_2019: bases, members, virtual functions; of the methods, those that the source uses).
#include <stdio.h>
#include <string>

class FutBinaryFileC
{
public:
    FutBinaryFileC(const std::string& fileId);
    virtual ~FutBinaryFileC();

    virtual bool openForRead(const std::string& fname);
    virtual bool openForOverwrite(const std::string& fname);
    virtual bool openForUpdate(const std::string& fname);
    virtual bool openForAppend(const std::string& fname);
    virtual bool writeHeader(const void* data, unsigned int size, unsigned int count);    // names of the parameters guessed, here and below
    virtual bool readHeader(void* data, unsigned int size, unsigned int count);
    virtual bool write(const void* data, unsigned int size, unsigned int count);
    virtual bool read(void* data, unsigned int size, unsigned int count);
    virtual bool seek(long offset);
    virtual void close();
    virtual bool valid() const;

    const std::string& getFileName() const { return m_fname; }

private:
    std::string m_fname;    // 0x08
    std::string fileId;     // 0x28
    FILE* fptr;             // 0x48
};
