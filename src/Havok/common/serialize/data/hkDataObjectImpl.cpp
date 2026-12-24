// Functions of Havok/common/serialize/data/hkDataObjectImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141938370
namespace ns_hkDataObjectImpl_assignValueImpl {
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObject_Value;

// Havok 2014.1 hkTypeManager.h, only what this function uses.
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type
		{
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }
			__forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

struct hkDataObject_Handle
{
	void* p0;
	void* p1;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void addReference() const
		{
			++m_count;
		}

		void removeReference() const
		{
			if (--m_count == 0)
			{
				delete this;
			}
		}

		void addExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
			addReference();
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray( MemberHandle handle ) = 0;
		virtual const char* asString( MemberHandle handle ) = 0;
		virtual hkInt64 asInt( MemberHandle handle ) = 0;
		virtual hkDataObjectImpl* asObject( MemberHandle handle ) = 0;
		virtual const hkReal* asVec( MemberHandle handle, int nreal ) = 0;
		virtual hkReal asReal( MemberHandle handle ) = 0;
		virtual void assign( MemberHandle handle, const Value& valueIn ) = 0;
		virtual void assign( MemberHandle handle, hkDataObjectImpl* value ) = 0;
		virtual void assign( MemberHandle handle, hkDataArrayImpl* value ) = 0;
		virtual void assign( MemberHandle handle, const char* value ) = 0;
		virtual void assign( MemberHandle handle, hkReal r ) = 0;
		virtual void assign( MemberHandle handle, hkHalf r ) = 0;
		virtual void assign( MemberHandle handle, const hkReal* r, int nreal ) = 0;
		virtual void assign( MemberHandle handle, int valueIn ) = 0;
		virtual void assign( MemberHandle handle, hkInt64 valueIn ) = 0;
		virtual void getMemberInfo(MemberHandle handle, hkDataClass_MemberInfo& infoOut) = 0;
		virtual hkBool32 isSet(MemberHandle handle) = 0;
		virtual hkBool32 createdDuringPatching() const = 0;
		virtual void destroy() = 0;
		virtual void destroyMember( const char* name ) = 0;
		virtual void getAllMemberHandles(hkArrayBase<MemberHandle>& handles) const = 0;

		static void __cdecl assignValueImpl( hkDataObjectImpl* dstObj, MemberHandle handle, const Value& valueIn );
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl, only what this function uses.
class hkDataObject
{
	public:
		__forceinline hkDataObject(hkDataObjectImpl* i)
			: m_impl(i)
		{
			if( m_impl )
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataObject_Value
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Type Type;

		Type getType() const;

		__forceinline hkInt64 asInt64() const
		{
			return m_impl->asInt(m_handle);
		}

		__forceinline int asInt() const
		{
			return (int)asInt64();
		}

		__forceinline const hkReal* asVec(int n) const
		{
			return m_impl->asVec(m_handle, n);
		}

		__forceinline const char* asString() const
		{
			return m_impl->asString(m_handle);
		}

		__forceinline hkDataObject asObject() const
		{
			return hkDataObject( m_impl->asObject(m_handle) );
		}

		__forceinline hkReal asReal() const
		{
			return m_impl->asReal(m_handle);
		}

		hkDataObjectImpl* m_impl;
		MemberHandle m_handle;
};

// src: PC_PDB_2019 0x141938370
void hkDataObjectImpl::assignValueImpl( hkDataObjectImpl* dstObj, MemberHandle handle, const Value& valueIn )
{
	hkDataObject_Type type = valueIn.getType();
	switch( type->getSubType() )
	{
		case hkTypeManager::SUB_TYPE_CLASS:
		case hkTypeManager::SUB_TYPE_POINTER:
		{
			dstObj->assign( handle, valueIn.asObject().getImplementation() );
			break;
		}
		case hkTypeManager::SUB_TYPE_BYTE:
		case hkTypeManager::SUB_TYPE_INT:
		{
			dstObj->assign( handle, valueIn.asInt() );
			break;
		}
		case hkTypeManager::SUB_TYPE_REAL:
		{
			dstObj->assign( handle, valueIn.asReal() );
			break;
		}
		case hkTypeManager::SUB_TYPE_TUPLE:
		{
			if( type->getParent()->isReal() )
			{
				const int numReals = hkTypeManager_Type_getTupleSize(type);
				dstObj->assign( handle, valueIn.asVec(numReals), numReals );
			}
			break;
		}
		case hkTypeManager::SUB_TYPE_CSTRING:
		{
			dstObj->assign( handle, valueIn.asString() );
			break;
		}
		case hkTypeManager::SUB_TYPE_ARRAY:
		default:
		{
			break;
		}
	}
}
}   // namespace ns_hkDataObjectImpl_assignValueImpl
