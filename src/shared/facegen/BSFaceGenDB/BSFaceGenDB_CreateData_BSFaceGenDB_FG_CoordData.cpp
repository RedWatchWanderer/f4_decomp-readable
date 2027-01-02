#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x14066dc80
// Shared/FaceGen/BSFaceGenDB.cpp: BSFaceGenDB::`anonymous namespace'::CreateData<BSFaceGenDB::FG::CoordData>


extern __declspec(thread) int etMemContextS;   // current memory context

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};

namespace BSResource
{
	class Stream;
}

template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class FutBinaryFileC
{
public:
	virtual ~FutBinaryFileC();
	virtual bool openForRead(const std::basic_string<char,std::char_traits<char>,std::allocator<char> >&);
	virtual bool openForOverwrite(const std::basic_string<char,std::char_traits<char>,std::allocator<char> >&);
	virtual bool openForUpdate(const std::basic_string<char,std::char_traits<char>,std::allocator<char> >&);
	virtual bool openForAppend(const std::basic_string<char,std::char_traits<char>,std::allocator<char> >&);
	virtual bool writeHeader(const void*, unsigned int, unsigned int);
	virtual bool readHeader(void*, unsigned int, unsigned int);
	virtual bool write(const void*, unsigned int, unsigned int);
	virtual bool read(void*, unsigned int, unsigned int);
	virtual bool seek(long);
	virtual void close();

	std::string m_fname;    // 08
	char m_pad28[0x38];    // 28
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
	virtual ~BSResourceFaceGenBinaryFile() { close(); }

	bool openForRead(const std::string& arName, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream);
	virtual bool openForRead(const std::basic_string<char,std::char_traits<char>,std::allocator<char> >&);
	virtual bool readHeader(void*, unsigned int, unsigned int);
	virtual bool read(void*, unsigned int, unsigned int);
	virtual bool seek(long);
	virtual void close();
};

// 0x140669dd0: constructs a BSResourceFaceGenBinaryFile in place
unsigned char* InitializeBSResourceFaceGenBinaryFile(unsigned char* apFile, const void* apID);

void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);   // BSFixedString::BSFixedString(const char*)

// BSFixedString member constructed from a C string
struct FixedName
{
	FixedName(const char* apText) { BSFixedString_ctor_char(&sName, apText); }
	BSFixedString sName;
};

struct FanFgFileDataS
{
	FanFgFileDataS();
	char m_data[0xb8];
};

bool fanReadFgFile(FutBinaryFileC& arFile, FanFgFileDataS& arData);

namespace BSFaceGenDB
{
	namespace FG
	{
		struct CoordData
		{
			__forceinline CoordData(FutBinaryFileC& arFile) : uiRefCount(0), Name(arFile.m_fname.c_str()) { fanReadFgFile(arFile, Data); }

			static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

			unsigned int uiRefCount;   // 00
			FixedName Name;          // 08
			FanFgFileDataS Data;     // 10
		};
	}
}

BSFaceGenDB::FG::CoordData* BSFaceGenDB_CreateData_BSFaceGenDB_FG_CoordData(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream,
	const char* apNameText, const std::string& arID)
{
	AutoMemContext kMemContext(0x4d);
	BSFaceGenDB::FG::CoordData* pData = 0;
	// The local BSResourceFaceGenBinaryFile: constructed in place by 0x140669dd0 (bound in the symbol map as
	// InitializeBSResourceFaceGenBinaryFile) and destroyed with the class's inline destructor.
	union
	{
		unsigned char acBuffer[sizeof(BSResourceFaceGenBinaryFile)];
		void* pAlign;
	} facegenFile;
	InitializeBSResourceFaceGenBinaryFile(facegenFile.acBuffer, &arID);
	BSResourceFaceGenBinaryFile& kFile = *reinterpret_cast<BSResourceFaceGenBinaryFile*>(facegenFile.acBuffer);
	if (kFile.openForRead(std::string(apNameText), arspStream))
	{
		pData = new BSFaceGenDB::FG::CoordData(kFile);
	}
	kFile.BSResourceFaceGenBinaryFile::~BSResourceFaceGenBinaryFile();
	return pData;
}
