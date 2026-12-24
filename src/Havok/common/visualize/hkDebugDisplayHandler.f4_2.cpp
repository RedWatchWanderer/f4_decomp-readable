// Functions of Havok/common/visualize/hkDebugDisplayHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419d05c0
namespace ns_hkDebugDisplayHandler_addGeometryLazily {
// Havok 2014.1 hkGeometry.h
struct hkGeometry
{
	enum GeometryType
	{
		GEOMETRY_STATIC,
		GEOMETRY_DYNAMIC_VERTICES
	};
};

// Havok 2014.1 hkDisplayGeometryTypes.h
enum hkDisplayGeometryType
{
	HK_DISPLAY_RECTANGLE = 0,
	HK_DISPLAY_SPHERE,
	HK_DISPLAY_BOX,
	HK_DISPLAY_AABB,
	HK_DISPLAY_CONE,
	HK_DISPLAY_SEMICIRCLE,
	HK_DISPLAY_CONVEX,
	HK_DISPLAY_PLANE,
	HK_DISPLAY_CAPSULE,
	HK_DISPLAY_CYLINDER,
	HK_DISPLAY_TAPERED_CAPSULE,
	HK_DISPLAY_MESH,
	HK_DISPLAY_WIREFRAME
};

// Havok 2014.1 hkDisplayGeometry.h
class hkDisplayGeometry : public hkReferencedObject
{
	public:
		virtual ~hkDisplayGeometry();
		inline hkGeometry* getGeometry() { return m_geometry; }
		inline hkDisplayGeometryType getType() const { return m_type; }
		virtual void buildGeometry() = 0;
		virtual void getWireframeGeometry( hkArrayBase<hkVector4>& lines, hkMemoryAllocator& a ) = 0;
	protected:
		hkGeometry* m_geometry;
		hkTransform m_transform;
		hkDisplayGeometryType m_type;
};

// Havok 2014.1 hkDisplayGeometryBuilder.h
class hkDisplayGeometryBuilder : public hkReferencedObject
{
	public:
		virtual void buildDisplayGeometries( const hkReferencedObject* source, hkArray<hkDisplayGeometry*>& displayGeometries ) = 0;
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
	public:
		virtual ~hkDebugDisplayHandler() {}
		virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
		virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransform& transform, hkUlong id, int tag, hkUlong shapeIdHint, hkGeometry::GeometryType createDyanamicGeometry = hkGeometry::GEOMETRY_STATIC) = 0;
		virtual hkResult addGeometryLazily( const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransform& transform, hkUlong id, int tag, hkUlong shapeIdHint);
};

// src: PC_PDB_2019 0x1419d05c0
hkResult hkDebugDisplayHandler::addGeometryLazily( const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransform& transform, hkUlong id, int tag, hkUlong shapeIdHint )
{
	hkInplaceArray<hkDisplayGeometry*, 8> displayGeometries;
	builder->buildDisplayGeometries( source, displayGeometries );

	for ( int i = displayGeometries.getSize() - 1; i >= 0; --i )
	{
		if ( ( displayGeometries[i]->getType() == HK_DISPLAY_CONVEX ) && ( displayGeometries[i]->getGeometry() == 0 ) )
		{
			{
				// HK_REPORT from hkError.h
				char reportBuf[512];
				hkErrStream ostr(reportBuf,sizeof(reportBuf));
				ostr << "Unable to build display geometry from source";
				hkError::messageReport(-1, reportBuf, "hkDebugDisplayHandler.cpp", 228);
			}
			displayGeometries[i]->removeReference();
			displayGeometries.removeAt( i );
		}
	}

	hkResult result = HK_FAILURE;
	if ( displayGeometries.getSize() > 0 )
	{
		result = addGeometry( displayGeometries, transform, id, tag, shapeIdHint );
	}
	hkReferencedObject::removeReferences( displayGeometries.begin(), displayGeometries.getSize() );
	return result;
}
}   // namespace ns_hkDebugDisplayHandler_addGeometryLazily
