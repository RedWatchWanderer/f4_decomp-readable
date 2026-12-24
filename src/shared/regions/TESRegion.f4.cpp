// Functions of shared/regions/TESRegion in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b61ce0
namespace ns_atexit_sRegionFactory {
// Destroys the global ConcreteFormFactory<TESRegion, 61>: clears the factory slot of form type 61 (0x3d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESRegion;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESRegion (form type 61).
extern ConcreteFormFactory<TESRegion, 61> sRegionFactory;

// Destroys the global factory at shutdown.
void atexit_sRegionFactory()
{
    sRegionFactory.ConcreteFormFactory<TESRegion, 61>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sRegionFactory
