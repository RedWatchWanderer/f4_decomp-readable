// Functions of Havok/common/visualize/serialize/hkObjectSerialize in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a9c0a0
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hkObjectSerialize_writeObject_hkObjectSerialize_4 {

class hkMonitorStream;

// hkMonitorStream__m_instance, the thread-local slot of the monitor stream (not named in the shared map).
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses.
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// hkError::messageWarning (name missing from the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkVtableClassRegistry.h, only what this function uses.
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
	public:
		virtual void registerVtable( const void* vtable, const hkClass* klass );
		virtual const hkClass* getClassFromVtable( const void* vtable );
		virtual const hkClass* getClassFromVirtualInstance( const void* obj ) const;
};

class hkTypeInfo;
class hkTypeInfoRegistry;
class hkClassNameRegistry;

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject, public hkSingleton<hkBuiltinTypeRegistry>
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
		virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
		virtual void addType( const hkTypeInfo* info, const hkClass* klass );
		virtual void reinitialize() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not named in the shared map)
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// Havok 2014.1 hkOArchive.h, only what this function uses.
class hkOArchive : public hkReferencedObject
{
	public:
		virtual ~hkOArchive();
		int writeRaw( const void* buf, int nbytes );

	protected:
		hkRefPtr<hkStreamWriter> m_writer;
		hkBool m_byteSwap;
};

// hkOArchive::write8u, write32, write32u (names missing from the shared map)
void hkOArchive_write8u(hkOArchive* archive, hkUchar u);
void hkOArchive_write32(hkOArchive* archive, hkInt32 i);
void hkOArchive_write32u(hkOArchive* archive, hkInt32 i);

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum BidirectionalCommands
	{
		HK_LIVE_OBJECT = 0x40
	};
}

// Havok 2014.1 hkStructureLayout.h
class hkStructureLayout
{
	public:
		struct LayoutRules
		{
			hkUint8 m_bytesInPointer;
			hkUint8 m_littleEndian;
			hkUint8 m_reusePaddingOptimization;
			hkUint8 m_emptyBaseClassOptimization;
		};

		hkStructureLayout();
		hkStructureLayout( const LayoutRules& rules );

		static const LayoutRules MsvcWin32LayoutRules;

	protected:
		LayoutRules m_rules;
};

// Havok 2014.1 hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0x0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache;
};

// Havok 2014.1 hkPackfileWriter.h, only what this function uses.
class hkPackfileWriter : public hkReferencedObject
{
	public:
		class AddObjectListener;

		struct Options
		{
			Options()
				:	m_userTag(0),
				m_writeMetaInfo(false),
				m_writeSerializedFalse(false),
				m_contentsVersion(0)
			{
			}

			hkUint32 m_userTag;
			hkStructureLayout m_layout;
			hkBool m_writeMetaInfo;
			hkBool m_writeSerializedFalse;
			const char* m_contentsVersion;
			hkArray<hkUint16> m_truePredicates;
		};
};

// Havok 2014.1 hkSerializeUtil.h, only what this function uses.
namespace hkSerializeUtil
{
	enum SaveOptionBits
	{
		SAVE_DEFAULT = 0x00
	};

	struct SaveOptions : public hkFlags<SaveOptionBits, int>
	{
		SaveOptions(SaveOptionBits b=SAVE_DEFAULT) : hkFlags<SaveOptionBits,int>(b) {}
	};

	hkResult __cdecl savePackfile( const void* object, const hkClass& klass, hkStreamWriter* writer, const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener=0, SaveOptions options=SAVE_DEFAULT );
}

// Havok 2014.1 hkDataObjectImpl.h, only what this function uses.
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void removeReference() const
		{
			if(--m_count == 0 )
			{
				delete this;
			}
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
};

// Havok 2014.1 hkDataObject.h, hkDataObject.inl, only what this function uses.
class hkDataObject
{
	public:
		__forceinline ~hkDataObject()
		{
			if( m_impl )
			{
				m_impl->removeExternalReference();
			}
		}

	protected:
		hkDataObjectImpl* m_impl;
};

// Havok 2014.1 hkDataObject.h, only what this function uses.
class hkDataWorld : public hkReferencedObject
{
};

class hkDataClassNative;
class hkClassNameRegistry;
class hkTypeInfoRegistry;

// Havok 2014.1 hkCachedHashMap.h, hkStringMap.h, hkStorageStringMap.h, only the layout.
struct hkStringMapOperations
{
};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};

		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
};

// Havok 2014.1 hkFreeList.h, only the layout.
class hkFreeList
{
	public:
		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hk_size_t m_numElements;
		};

	protected:
		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:
		hk_size_t m_numFreeElements;
};

// Havok 2014.1 hkTypeManager.h, only the layout.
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

		struct Type;

		hkTypeManager();
		~hkTypeManager();

		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
		hkStorageStringMap<Type*> m_classMap;
		hkPointerMultiMap<hkUint32, Type*> m_typeMultiMap;
		hkFreeList m_typeFreeList;
};

// Havok 2014.1 hkDataObjectNative.h, only what this function uses.
class hkDataWorldNative : public hkDataWorld
{
	public:
		hkDataWorldNative( hkBool accessSerializeIgnored = false );
		~hkDataWorldNative();
		virtual hkDataObject getContents() const;
		void setContents( void* object, const hkClass& klass );

		hkRefPtr<const hkClassNameRegistry> m_reg;
		hkRefPtr<const hkVtableClassRegistry> m_vtable;
		hkRefPtr<const hkTypeInfoRegistry> m_infoReg;
		mutable hkStringMap<hkDataClassNative*> m_classes;
		hkVariant m_contents;
		hkBool m_accessSerializeIgnored;
		hkTypeManager m_typeManager;
		hkArray<hkUint8> m_buffer;
};

// Havok 2014.1 hkTagfileWriter.h
class hkTagfileWriter : public hkReferencedObject
{
	public:
		class AddDataObjectListener : public hkReferencedObject
		{
			public:
				virtual hkDataObject addDataObjectCallback( const hkDataObject& object ) = 0;
		};

		struct Options
		{
			Options():
				m_verbose(false),
				m_exact(true),
				m_writeSerializeIgnored(false)
			{
			}

			hkBool m_verbose;
			hkBool m_exact;
			hkBool m_writeSerializeIgnored;
			hkArray<hkUint16> m_truePredicates;
		};

		virtual hkResult save( const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options()) = 0;
};

// Havok 2014.1 hkBinaryTagfileWriter.h
class hkBinaryTagfileWriter : public hkTagfileWriter
{
	public:
		virtual hkResult save( const hkDataObject& obj, hkStreamWriter* stream, AddDataObjectListener* userListener, const Options& options = Options() );
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
	public:
		static void __cdecl writeObject( hkDisplaySerializeOStream* stream,
						hkReferencedObject* object,
						bool writePacketSize,
						bool writePackfile,
						hkStructureLayout layout = hkStructureLayout::MsvcWin32LayoutRules,
						hkPlatformObjectWriter::Cache* cache = 0,
						hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED);
	protected:
		hkObjectSerialize() {}
};

// src: PC_PDB_2019 0x141a9c0a0
void hkObjectSerialize::writeObject( hkDisplaySerializeOStream* stream, hkReferencedObject* objectParam, bool writePacketSize, bool writePackfile, hkStructureLayout layout, hkPlatformObjectWriter::Cache* cache, hkObjectCopier::ObjectCopierFlags flags )
{
	// Q14: a working copy of the object parameter, written only for the bytes. With it the compiler leaves the
	// parameter's home slot free and keeps the unused hkResult of save / savePackfile there, as the game's frame
	// does (rbx/rsi saved in home slots, rdi/r12 pushed); without it that hkResult gets a frame slot and every
	// frame local sits 8 bytes off. It changes nothing else.
	hkReferencedObject* object = objectParam;   // src: reasoned (same value as the parameter)

	HK_TIMER_BEGIN("write obj", 0);

	hkArray<char> buf;
	hkOstream ostream(buf);

	const hkClass* klass = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(object);
	if (klass)
	{
		if (!writePackfile)
		{
			hkDataWorldNative world;
			world.setContents(object, *klass);
			hkBinaryTagfileWriter().save(world.getContents(), ostream.getStreamWriter(), 0);
		}
		else
		{
			hkPackfileWriter::Options options;
			options.m_layout = layout;
			hkSerializeUtil::savePackfile(object, *klass, ostream.getStreamWriter(), options);
		}

		int packetSize = buf.getSize() + 5;
		if (writePacketSize)
		{
			hkOArchive_write32u(stream, packetSize);
		}
		HK_MONITOR_ADD_VALUE("bytes", float(packetSize), HK_MONITOR_TYPE_INT);

		hkOArchive_write8u(stream, hkVisualDebuggerProtocol::HK_LIVE_OBJECT);
		hkOArchive_write32(stream, buf.getSize());
		stream->writeRaw(buf.begin(), buf.getSize());

		HK_TIMER_END();
	}
	else
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Class not found";
		hkError_messageWarning(0x472133e, assertBuf, "Serialize\\hkObjectSerialize.cpp", 318);
	}
}
}   // namespace ns_hkObjectSerialize_writeObject_hkObjectSerialize_4
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a9c420
#pragma push_macro("HK_MONITOR_ADD_VALUE")
#pragma push_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma push_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma push_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma push_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma push_macro("HK_MONITOR_TYPE_INT")
#pragma push_macro("HK_MONITOR_TYPE_TIMER")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hkObjectSerialize_readObject_hkDisplaySerializeIStream_hkSerializeUtil_ErrorDetails {
class hkMonitorStream;

// hkMonitorStream::m_instance, the thread-local slot of the monitor stream (not named in the shared map)
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// Havok 2014.1 hkMonitorStream.h, hkMonitorStream.inl, only what this function uses
class hkMonitorStream
{
	public:

		typedef hkUint32 TimerValue;

		static hkMonitorStream& getInstance()
		{
			return *hkMonitorStream_m_instance.getData();
		}

		__forceinline char* __cdecl getEnd() { return m_end.val(); }
		__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
		__forceinline hkBool __cdecl memoryAvailable( ) { return getEnd() < getCapacityMinus16(); }
		__forceinline void __cdecl setEnd(char* ptr) {  m_end = ptr; }

		struct Command
		{
			const char* m_commandAndMonitor;
		};

		struct AddValueCommand : public hkMonitorStream::Command
		{
			float m_value;
		};

		struct TimerCommand : public hkMonitorStream::Command
		{
			TimerValue m_time0;
			TimerValue m_time1;

			__forceinline void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }
		};

	protected:

		hkPadSpu<char*> m_start;
		hkPadSpu<char*> m_end;
		hkPadSpu<char*> m_capacity;
		hkPadSpu<char*> m_capacityMinus16;
		hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_MONITOR_TYPE_TIMER "t"
#define HK_MONITOR_TYPE_INT "i"
#define HK_MONITOR_COMMAND_BEGIN_TIMER "T"
#define HK_MONITOR_COMMAND_END_TIMER "E"
#define HK_MONITOR_COMMAND_ADD_VALUE "M"
#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND HK_MONITOR_TYPE_TIMER NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_MONITOR_ADD_VALUE_INTERN( STREAM, NAME, VALUE, MONITOR_TYPE ) { if ( STREAM.memoryAvailable() ) { hkMonitorStream::AddValueCommand* __restrict h = reinterpret_cast<hkMonitorStream::AddValueCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = HK_MONITOR_COMMAND_ADD_VALUE MONITOR_TYPE NAME; h->m_value = VALUE; (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, HK_MONITOR_COMMAND_BEGIN_TIMER, OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", HK_MONITOR_COMMAND_END_TIMER, 0 ); }
#define HK_MONITOR_ADD_VALUE( NAME, VALUE, MONITOR_TYPE ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_MONITOR_ADD_VALUE_INTERN( mStream, NAME, VALUE, MONITOR_TYPE ); }

// hkError::messageWarning (not in the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		hkBool isSuperClass(const hkClass& k) const;
};

// hkReferencedObjectClass (not in the shared map)
extern "C" const hkClass hkReferencedObjectClass_2;

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
	public:
		virtual const char* getName() const = 0;
		virtual const hkClass* getClassByName(const char* className) const = 0;
};

class hkTypeInfoRegistry;
class hkVtableClassRegistry;

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not in the shared map)
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// Havok 2014.1 hkResource.h
class hkResource : public hkReferencedObject
{
	public:
		struct Export
		{
			const char* name;
			void* data;
		};

		struct Import
		{
			const char* name;
			void** location;
		};

		virtual const char* getName() const = 0;
		virtual ~hkResource() { }
		virtual void callDestructors() { }
		virtual void getImportsExports( hkArray<Import>& impOut, hkArray<Export>& expOut ) const = 0;
		virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const = 0;

		template<typename T>
		T* getContents() const;

		virtual const char* getContentsTypeName() const = 0;
};

// Havok 2014.1 hkObjectResource.h
class hkObjectResource : public hkResource
{
};

// Havok 2014.1 hkSerializeUtil.h
namespace hkSerializeUtil
{
	struct ErrorDetails;

	enum LoadOptionBits
	{
		LOAD_DEFAULT			= 0x00,
		LOAD_FAIL_IF_VERSIONING	= 0x01,
		LOAD_FORCED = 0x02,
	};

	struct LoadOptions : public hkFlags<LoadOptionBits, int>
	{
		LoadOptions(LoadOptionBits b=LOAD_DEFAULT) : hkFlags<LoadOptionBits,int>(b), m_classNameReg(0), m_typeInfoReg(0) {}

		const hkClassNameRegistry* m_classNameReg;
		const hkTypeInfoRegistry* m_typeInfoReg;
	};

	hkObjectResource* __cdecl loadOnHeap( const void* buf, int buflen, ErrorDetails* errorOut=0, LoadOptions options=LOAD_DEFAULT );
}

// Havok 2014.1 hkIArchive.h, hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
	public:
		__forceinline hkInt32 read32()		{	hkInt32 t; readArrayGeneric(&t, sizeof(hkInt32), 1); return t;	}

		void readArrayGeneric(void* buf, int sizeelem, int nelem);
		int readRaw(void* buf, int nbytes);
};

// Havok 2014.1 hkDisplaySerializeIStream.h
class hkDisplaySerializeIStream : public hkIArchive
{
};

// Havok 2014.1 hkObjectSerialize.h
class hkObjectSerialize
{
	public:
		static hkReferencedObject* __cdecl readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails );
};

// src: PC_PDB_2019 0x141a9c420
hkReferencedObject* hkObjectSerialize::readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails )
{
	HK_TIMER_BEGIN("read obj", 0);

	hkArray<char> buf;
	int bufSize = stream->read32();
	buf.setSize(bufSize);
	stream->readRaw(buf.begin(), bufSize);

	HK_MONITOR_ADD_VALUE("bytes", float(bufSize), HK_MONITOR_TYPE_INT);

	hkObjectResource* res = hkSerializeUtil::loadOnHeap(buf.begin(), buf.getSize(), &errorDetails, hkSerializeUtil::LOAD_FAIL_IF_VERSIONING);
	hkReferencedObject* obj = 0;
	if (res)
	{
		const hkClassNameRegistry* classReg = hkSingleton_hkBuiltinTypeRegistry_s_instance->getClassNameRegistry();
		const hkClass* klass = classReg->getClassByName( res->getContentsTypeName() );
		if (klass)
		{
			if ( hkReferencedObjectClass_2.isSuperClass(*klass) )
			{
				obj = res->getContents<hkReferencedObject>();
				obj->addReference();
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Object is not a referenced object.  Ignoring";
				hkError_messageWarning(0x4fda0111, assertBuf, "Serialize\\hkObjectSerialize.cpp", 370);
			}
		}
		else
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Object hkClass not found.  Ignoring.";
			hkError_messageWarning(0x4fda0112, assertBuf, "Serialize\\hkObjectSerialize.cpp", 375);
		}
		res->removeReference();
	}
	else
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Object could not be read from tagfile.";
		hkError_messageWarning(0x4fda0113, assertBuf, "Serialize\\hkObjectSerialize.cpp", 382);
	}

	HK_TIMER_END();
	return obj;
}
}   // namespace ns_hkObjectSerialize_readObject_hkDisplaySerializeIStream_hkSerializeUtil_ErrorDetails
#pragma pop_macro("HK_MONITOR_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_ADD_VALUE_INTERN")
#pragma pop_macro("HK_MONITOR_COMMAND_ADD_VALUE")
#pragma pop_macro("HK_MONITOR_COMMAND_BEGIN_TIMER")
#pragma pop_macro("HK_MONITOR_COMMAND_END_TIMER")
#pragma pop_macro("HK_MONITOR_TYPE_INT")
#pragma pop_macro("HK_MONITOR_TYPE_TIMER")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a9c7a0
namespace ns_writeData {
class hkOArchive {
public:
    hkUint8 m_pad[0x18];
    hkOArchive(hkStreamWriter* sw, hkBool byteSwap);
    virtual ~hkOArchive();
};

extern "C" {
    void hkOArchive_write64u(hkOArchive* oa, hkUint64 v);
    void hkOArchive_write32u(hkOArchive* oa, hkUint32 v);
    void hkOArchive_write32(hkOArchive* oa, hkInt32 v);
}

struct LocalFixup {
    hkInt32 m_from;
    hkInt32 m_to;
};

struct GlobalFixup {
    hkInt32 m_from;
    hkInt32 m_pad0;
    hkUint64 m_to;
    hkUint64 m_class;
    hkUint64 m_pad1;
};

struct FixupData {
    hkArray<LocalFixup> m_localFixups;
    hkArray<GlobalFixup> m_globalFixups;
};

int writePacket(
    hkStreamWriter* writer,
    hkUint64 a,
    hkUint64 b,
    const void* payload,
    hkUint32 payloadSize,
    const FixupData* fixups,
    int byteSwap)
{
    hkOArchive oa(writer, byteSwap != 0);
    hkOArchive_write64u(&oa, a);
    if (!writer->isOk()) {
        return -1;
    }
    hkOArchive_write64u(&oa, b);
    if (!writer->isOk()) {
        return -1;
    }
    hkUint32 numLocal = (hkUint32)fixups->m_localFixups.getSize();
    hkOArchive_write32u(&oa, numLocal);
    int written = 0x14;
    for (hkUint32 i = 0; i < numLocal; ++i) {
        hkOArchive_write32(&oa, fixups->m_localFixups[i].m_from);
        hkOArchive_write32(&oa, fixups->m_localFixups[i].m_to);
        if (!writer->isOk()) {
            return -1;
        }
        written += 8;
    }
    hkUint32 numGlobal = (hkUint32)fixups->m_globalFixups.getSize();
    hkOArchive_write32u(&oa, numGlobal);
    written += 4;
    for (hkUint32 i = 0; i < numGlobal; ++i) {
        hkOArchive_write32(&oa, fixups->m_globalFixups[i].m_from);
        hkOArchive_write64u(&oa, fixups->m_globalFixups[i].m_to);
        hkOArchive_write64u(&oa, fixups->m_globalFixups[i].m_class);
        if (!writer->isOk()) {
            return -1;
        }
        written += 0x14;
    }
    hkOArchive_write32u(&oa, payloadSize);
    if (!writer->isOk()) {
        return -1;
    }
    written += 4;
    writer->write(payload, (int)payloadSize);
    if (!writer->isOk()) {
        return -1;
    }
    written += (int)payloadSize;
    return written;
}
}   // namespace ns_writeData
