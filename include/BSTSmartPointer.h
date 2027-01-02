// BSTSmartPointer.h: the engine's counted pointer BSTSmartPointer<T, RefCount> (in the original: bssystem/bstsmartpointer.h),
// one definition for all its types. The second argument says how an object is counted: BSTSmartPointerIntrusiveRefCount
// (the object counts itself) or BSTSmartPointerHavokRefCount (a Havok object). Acquire and Release are declared only: the
// game has one copy per class of them, and this header does not need the class to be defined.
// Names and parameters are those of the original type records (1.10.155).
// Some classes have a layout-only specialization of their own (BSTSmartPointer_<class>_....h); do not use both for one class.
#pragma once
#include "f4_common.h"

template<class T0, template<class> class T1> class BSTSmartPointer;

template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static T0* Acquire(T0* apObject);    // adds a reference; the object itself, which may be null
    static void Release(T0* apObject);   // takes a reference away and deletes the object with the last one
};

// The bodies need the complete class of the object (at least its count and its destructor), so they are opt-in.
#if defined(BSTSMARTPOINTER_SPECIAL_MEMBERS)
template<class T0> T0* BSTSmartPointerIntrusiveRefCount<T0>::Acquire(T0* apObject)
{
    if (apObject)
        apObject->IncRef();
    return apObject;
}

template<class T0> void BSTSmartPointerIntrusiveRefCount<T0>::Release(T0* apObject)
{
    if (apObject && !apObject->DecRef())
        delete apObject;
}
#endif

template<class T0> struct BSTSmartPointerHavokRefCount
{
    static T0* Acquire(T0* apObject);
    static void Release(T0* apObject);
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { T1<T0>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { T1<T0>::Acquire(arOther.pPtr); }
    template<class T2> BSTSmartPointer(const BSTSmartPointer<T2, T1>& arOther) : pPtr(arOther.GetPtr()) { T1<T2>::Acquire(arOther.GetPtr()); }
#if defined(BSTSMARTPOINTERCONVERT_SPECIAL_MEMBERS)
    // opt-in: takes over a pointer to a derived class that is about to end
    template<class T2> BSTSmartPointer(BSTSmartPointer<T2, T1>&& arOther) : pPtr(arOther.pPtr) { arOther.pPtr = nullptr; }
    template<class T2, template<class> class T3> friend class BSTSmartPointer;
#endif
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther) { SetPtr(arOther.pPtr); return *this; }
    const BSTSmartPointer& operator=(T0* apPtr) { SetPtr(apPtr); return *this; }
#if defined(BSTSMARTPOINTERMOVE_SPECIAL_MEMBERS)
    // opt-in: the assignment of a pointer that is about to end (kept copy 0x140863d20): the two change places
    const BSTSmartPointer& operator=(BSTSmartPointer&& arOther)
    {
        T0* poldPtr = pPtr;
        if (poldPtr != arOther.pPtr)
        {
            pPtr = arOther.pPtr;
            arOther.pPtr = poldPtr;
        }
        return *this;
    }
#endif
    T0* GetPtr() const { return pPtr; }
    T0* operator->() const { return pPtr; }
    T0& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }
    bool operator==(const T0* apPtr) const { return pPtr == apPtr; }
    bool operator!=(const T0* apPtr) const { return pPtr != apPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    bool operator!=(const BSTSmartPointer& arOther) const { return pPtr != arOther.pPtr; }

    void SetPtr(T0* apPtr)
    {
        T0* poldPtr = pPtr;
        if (apPtr != poldPtr)
        {
            pPtr = T1<T0>::Acquire(apPtr);
            T1<T0>::Release(poldPtr);
        }
    }

private:
    T0* pPtr;
};
