#include "BrushGeometry.h"
#include "ientity.h"
#include "../../radiant/brush.h"

#include <cmath>

namespace neoradiant
{
namespace
{
bool finiteVector( const Vector3& v ){
	return std::isfinite( v[0] ) && std::isfinite( v[1] ) && std::isfinite( v[2] );
}

bool hasRenderTexture( const FaceShader& shader ){
	if ( !shader.m_realised ) return false;
	const qtexture_t& texture = shader.state()->getTexture();
	return texture.texture_number != 0
		&& !shader_equal( texture.name, DEFAULT_NOTEX_NAME )
		&& !shader_equal( texture.name, DEFAULT_SHADERNOTEX_NAME );
}
}

bool evaluateBrush( scene::Instance& instance, BrushGeometry& polygons, GError** error ){
	const Matrix4& world = instance.localToWorld();
	const Matrix4 normalMatrix = matrix4_transposed( matrix4_affine_inverse( world ) );
	const bool reverse = matrix4_handedness( world ) == MATRIX4_RIGHTHANDED;

	Instance_getBounded( instance )->localAABB();
	const Brush& brush = Instance_getBrush( instance )->getBrush();
	const Entity& entity = *Node_getEntity( instance.path().parent() );
	const bool solid = !string_equal( entity.getKeyValue( "classname" ), "nr_walk" );
	constexpr int surfNoDraw = 0x80;
	for ( const auto& face : brush ) {
		if ( !face->contributes() ) {
			continue;
		}
		const std::size_t faceIndex = polygons.size();
		const FaceShader& shader = face->getShader();
		const ContentsFlagsValue& flags = shader.m_flags;
		const unsigned int shaderFlags = shader.shaderFlags();
		const bool render = solid && !( flags.m_surfaceFlags & surfNoDraw ) && !( shaderFlags & QER_NODRAW );
		if ( render && !hasRenderTexture( shader ) ) {
			g_set_error( error, g_quark_from_static_string( "neoradiant" ), 1,
			             "Face %zu needs the render texture '%s'. Load it or assign a different material.", faceIndex, face->GetShader() );
			const char* source = entity.getKeyValue( "source_id" );
			if ( !string_empty( source ) ) g_prefix_error( error, "Source %s. ", source );
			return false;
		}
		polygons.emplace_back();
		Polygon& polygon = polygons.back();
		polygon.face = faceIndex;
		polygon.material = face->GetShader();
		polygon.contentFlags = flags.m_contentFlags;
		polygon.surfaceFlags = flags.m_surfaceFlags;
		polygon.value = flags.m_value;
		polygon.shaderFlags = shaderFlags;
		polygon.render = render;
		polygon.normal = vector3_normalised( matrix4_transformed_direction( normalMatrix, face->plane3().normal() ) );
		if ( !finiteVector( polygon.normal ) ) {
			g_set_error( error, g_quark_from_static_string( "neoradiant" ), 1, "Face %zu has an invalid normal.", faceIndex );
			return false;
		}

		const Winding& winding = face->getWinding();
		polygon.corners.reserve( winding.numpoints );
		for ( std::size_t i = 0; i < winding.numpoints; ++i ) {
			const WindingVertex& vertex = winding[reverse ? winding.numpoints - 1 - i : i];
			Corner corner{ matrix4_transformed_point( world, vertex.vertex ), vertex.texcoord };
			if ( !finiteVector( corner.position ) || !std::isfinite( corner.uv[0] ) || !std::isfinite( corner.uv[1] ) ) {
				g_set_error( error, g_quark_from_static_string( "neoradiant" ), 1, "Face %zu has an invalid position or UV.", faceIndex );
				return false;
			}
			polygon.corners.push_back( corner );
		}
	}

	if ( polygons.empty() ) {
		g_set_error_literal( error, g_quark_from_static_string( "neoradiant" ), 1, "The brush has no contributing faces." );
		return false;
	}
	return true;
}
}
