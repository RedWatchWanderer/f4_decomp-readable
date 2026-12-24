#include "f4_common.h"

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* unk00;
};

struct BSPathingStreamRead { virtual void unk00base(); };

class PathingStreamMasterFileRead
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void readCount(uint32_t* count);
    char* current;
    void* pFile;

private:
    virtual bool DoRead(BSFixedString& arRetText);
};

extern "C" {
    __declspec(dllimport) errno_t memcpy_s(void*, rsize_t, const void*, rsize_t);
    void BSFixedString_operator_assign_BSFixedString_2(BSFixedString*, const BSFixedString&);
    void BSFixedString_operator_assign_BSFixedString(BSFixedString*, const BSFixedString&);
    void atexit_atonexit(void*);
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern const char string_2[];
    extern uint8_t atexit_BSFixedString_QEmptyString_empty;
}

inline void* operator new(size_t, void* address) { return address; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 0x14077c200
bool PathingStreamMasterFileRead::DoRead(BSFixedString& arRetText)
{
    uint32_t count = 0;
    this->readCount(&count);

    if (count != 0)
    {
        char buffer[260];
        memcpy_s(buffer, sizeof(buffer) - 1, this->current, count);
        uint32_t length = count < 259 ? count : 259;
        buffer[length] = 0;
        this->current += count;
        BSFixedString_operator_assign_BSFixedString_2(&arRetText, BSFixedString(buffer));
        return true;
    }

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign_BSFixedString(&arRetText, BSFixedString_QEmptyString_empty);
    return true;
}
