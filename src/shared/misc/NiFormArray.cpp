// Functions of shared/misc/NiFormArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/NiTMallocInterface.h"

// @f4 0x1401e1fd0  shared/misc/NiFormArray.cpp:18
namespace ns_NiFormArray_InsertFormAt {


// Gamebryo growable array with a 32-bit size.  src: PC_PDB_2019 (class name)
template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    // src: PC_PDB_2019 0x1401e2210
    void Compact();
    // src: PC_PDB_2019 0x1401e2400
    void SetSize(unsigned int maxSize);

    void SetAt(unsigned int index, const T& element)
    {
        if (index >= m_uiSize) {
            m_uiSize = index + 1;
            if (element != T(0)) {
                m_uiESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[index] == T(0)) {
                    m_uiESize++;
                }
            } else {
                if (m_pBase[index] != T(0)) {
                    m_uiESize--;
                }
            }
        }
        m_pBase[index] = element;
    }

    unsigned int SetAtGrow(unsigned int index, const T& element)
    {
        if (index >= m_uiMaxSize) {
            SetSize(index + m_uiGrowBy);
        }
        SetAt(index, element);
        return index;
    }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// Array of forms kept by the engine's form lists.  src: PC_PDB_2019 (class name)
class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> >
{
public:
    void InsertFormAt(unsigned int index, TESForm* form);
};

// Inserts a form at the index, shifting the following forms up; past the end it grows the array instead.
// src: PC_PDB_2019 0x1401e1fd0
void NiFormArray::InsertFormAt(unsigned int aiIndex, TESForm* apForm)
{
    Compact();
    if (aiIndex > m_uiSize) {
        SetAtGrow(aiIndex, apForm);
    } else {
        unsigned int newsize = m_uiSize + 1;
        if (m_uiMaxSize < newsize) {
            SetSize(newsize + m_uiGrowBy);
        }
        memmove(&m_pBase[aiIndex + 1], &m_pBase[aiIndex], (m_uiSize - aiIndex) * sizeof(TESForm*));
        m_uiSize++;
        m_uiESize = m_uiSize;
        m_pBase[aiIndex] = apForm;
    }
}
}   // namespace ns_NiFormArray_InsertFormAt

// @f4 0x1401e20f0  shared/misc/NiFormArray.cpp:49
namespace ns_NiFormArray_InsertArrayAt {
// src: PC_PDB_2019 0x1401e20f0
// NiFormArray::InsertArrayAt

extern "C" __declspec(dllimport) void* __stdcall memmove(void* destination, const void* source, size_t count);

class TESForm;


template <class T, class Allocator>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;

    void Compact();
    void SetSize(unsigned int uiMaxSize);
};

class NiFormArray : public NiTLargeArray<TESForm*, NiTMallocInterface<TESForm*> > {
public:
    void InsertArrayAt(unsigned int aiIndex, NiFormArray* apArray);
};

void NiFormArray::InsertArrayAt(unsigned int aiIndex, NiFormArray* apArray)
{
    Compact();
    apArray->Compact();
    unsigned int newsize = m_uiSize + apArray->m_uiSize;
    if (m_uiMaxSize < newsize)
        SetSize(m_uiGrowBy + newsize);
    memmove(m_pBase + (aiIndex + apArray->m_uiSize), m_pBase + aiIndex, (size_t)(m_uiSize - aiIndex) * sizeof(TESForm*));
    m_uiSize += apArray->m_uiSize;
    m_uiESize = m_uiSize;
    memcpy(m_pBase + aiIndex, apArray->m_pBase, (size_t)apArray->m_uiSize * sizeof(TESForm*));
}
}   // namespace ns_NiFormArray_InsertArrayAt

// @f4 0x1401e21a0  shared/misc/NiFormArray.cpp:73
namespace ns_NiFormArray_GetIndexForForm {
class TESForm;

// A list of forms.  src: modding community (Buffout 4 PDB)
class NiFormArray {
public:
    int32_t GetIndexForForm(TESForm* form);

    void* vtable;  // src: reasoned
    TESForm** m_pBase;  // src: reasoned
    uint32_t m_uiMaxSize;  // src: reasoned
    uint32_t m_uiSize;  // src: reasoned
};

// The form's index, or -1.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int32_t NiFormArray::GetIndexForForm(TESForm* apForm)
{
    if (apForm && m_uiSize) {
        for (uint32_t i = 0; i < m_uiSize; ++i) {
            if (m_pBase[i] == apForm) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace ns_NiFormArray_GetIndexForForm

// @f4 0x1401e21e0  shared/misc/NiFormArray.cpp:101
struct Array
{
    uint8_t unknown000[8];
    uint64_t* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
};

uint64_t NiFormArray_GetFormAt(Array* array, uint32_t aiIndex)
{
    if (aiIndex < array->m_uiSize)
        return array->m_pBase[aiIndex];
    return 0;
}

// @f4 0x1401e2200  gamebryo/corelibs/nimain/NiTCollection.h:31
extern void* NiMalloc_uint64(unsigned __int64 size);

// src: reasoned - allocates storage for a count of eight-byte elements.
void* AllocateEightByteElements(unsigned int uiNumElements)
{
    return NiMalloc_uint64(static_cast<unsigned __int64>(uiNumElements) * 8);
}

// @f4 0x1401e2210  gamebryo/corelibs/nimain/NiTLargeArray.inl:328
namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact {
// Gamebryo large array Compact: moves the non-null pointers to the front, then reallocates the storage to exactly
// the number of filled slots (or frees it when there are none).

void* NiMalloc_uint64(size_t a_size);
void NiFree_NiMemoryDefines(void* a_memory);

struct NiTLargeArray_TESForm_ptr_NiTMallocInterface_TESForm
{
	virtual void Unk00();

	void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact();

	void** m_pBase;        // 08
	uint32_t m_uiMaxSize;   // 10
	uint32_t m_uiSize;      // 14
	uint32_t m_uiESize;  // 18
	uint32_t m_uiGrowBy;    // 1C
};

void NiTLargeArray_TESForm_ptr_NiTMallocInterface_TESForm::NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact()
{
	if (m_uiESize == m_uiSize)
		return;

	if (m_uiESize) {
		for (uint32_t i = 0, j = 0; i < m_uiSize; i++) {
			if (m_pBase[i] != 0) {
				if (m_pBase[j] != m_pBase[i])
					m_pBase[j] = m_pBase[i];
				j++;
			}
		}
	}

	void** pSaveBase = m_pBase;
	m_uiSize = m_uiESize;
	m_uiMaxSize = m_uiSize;
	if (m_uiMaxSize > 0) {
		m_pBase = static_cast<void**>(NiMalloc_uint64(sizeof(void*) * m_uiMaxSize));
		for (uint32_t i = 0; i < m_uiSize; i++)
			m_pBase[i] = pSaveBase[i];
	} else {
		m_pBase = 0;
	}

	NiFree_NiMemoryDefines(pSaveBase);
}
}   // namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_Compact

// @f4 0x1401e2380  gamebryo/corelibs/nimain/NiTLargeArray.inl:185
// NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetAtGrow: NiTArray<T*>::SetAtGrow: grows the array (by the grow-by amount) when the
// index is beyond its capacity, then stores the element, keeping the highest-used size and
// the count of non-null elements up to date. Returns the index.

class PointerNiTArray
{
public:
    virtual void Unk_00();

    unsigned int NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetAtGrow(unsigned int uiIndex, void* const& element);
    void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(unsigned int a_maxSize);

    void SetAt(unsigned int a_index, void* const& a_element)
    {
        if (a_index >= m_uiSize) {
            m_uiSize = a_index + 1;
            if (a_element) {
                ++m_uiESize;
            }
        } else {
            if (a_element) {
                if (!m_pBase[a_index]) {
                    ++m_uiESize;
                }
            } else {
                if (m_pBase[a_index]) {
                    --m_uiESize;
                }
            }
        }
        m_pBase[a_index] = a_element;
    }

    void** m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

unsigned int PointerNiTArray::NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetAtGrow(unsigned int uiIndex, void* const& element)
{
    if (uiIndex >= m_uiMaxSize) {
        NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(uiIndex + m_uiGrowBy);
    }
    SetAt(uiIndex, element);
    return uiIndex;
}

// @f4 0x1401e2400  gamebryo/corelibs/nimain/NiTLargeArray.inl:75
namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
};

void* NiMalloc_uint64(unsigned __int64, int);
void NiFree_NiMemoryDefines(void*);

void NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize(Object* uiMaxSize, int apArg1)
{
    int cur;
    void* value2;
    void* pSaveBase;
    int cur2;
    int value5;
    int cur3;
    if (apArg1 != uiMaxSize->m_uiMaxSize)
    {
        if ((unsigned int)apArg1 < uiMaxSize->m_uiSize)
        {
            cur = apArg1;
            do
            {
                if (((void**)uiMaxSize->m_pBase)[(unsigned int)cur] != 0)
                {
                    value2 = uiMaxSize->m_pBase;
                    ((void**)uiMaxSize->m_pBase)[(unsigned int)cur] = 0;
                    --uiMaxSize->m_uiESize;
                }
                cur = cur + 1;
            } while (((unsigned int)(cur)) < uiMaxSize->m_uiSize);
            uiMaxSize->m_uiSize = apArg1;
        }
        pSaveBase = uiMaxSize->m_pBase;
        uiMaxSize->m_uiMaxSize = apArg1;
        if (apArg1 != 0)
        {
            uiMaxSize->m_pBase = (NiMalloc_uint64(((unsigned __int64)(unsigned int)apArg1) << 3, apArg1));
            cur2 = 0;
            if (uiMaxSize->m_uiSize > 0)
            {
                do
                {
                    (*(void**)((uint8_t*)uiMaxSize->m_pBase + (((unsigned __int64)(unsigned int)cur2) * 8))) = (*(void**)((uint8_t*)pSaveBase + (((unsigned __int64)(unsigned int)cur2) * 8)));
                    cur2 = cur2 + 1;
                } while (((unsigned int)(cur2)) < uiMaxSize->m_uiSize);
            }
            if (!(uiMaxSize->m_uiSize >= uiMaxSize->m_uiMaxSize))
            {
                value5 = uiMaxSize->m_uiSize;
                cur3 = value5;
                do
                {
                    ((void**)uiMaxSize->m_pBase)[(unsigned int)cur3] = 0;
                    cur3 = cur3 + 1;
                } while (((unsigned int)(cur3)) < uiMaxSize->m_uiMaxSize);
            }
        }
        else
        {
            uiMaxSize->m_pBase = 0;
        }
        NiFree_NiMemoryDefines(pSaveBase);
    }
}
}   // namespace ns_NiTLargeArray_TESForm_NiTMallocInterface_TESForm_SetSize
