#include "Scene.h"
#include "ientity.h"

namespace neoradiant
{
namespace
{
class CopyProperties : public Entity::Visitor
{
	MapEntity& m_entity;
public:
	explicit CopyProperties( MapEntity& entity ) : m_entity( entity ){}
	void visit( const char* key, const char* value ) override {
		m_entity.properties.emplace_back( key, value );
	}
};

class MapWalker : public scene::Traversable::Walker
{
	Scene& m_entities;
	mutable scene::Path m_path;
public:
	mutable std::string problem;

	MapWalker( Scene& entities, scene::Node& root ) :
		m_entities( entities ), m_path( makeReference( root ) ){}

	bool pre( scene::Node& node ) const override {
		m_path.push( makeReference( node ) );
		if ( node.isRoot() || !problem.empty() ) {
			return false;
		}
		if ( Entity* entity = Node_getEntity( node ) ) {
			const bool container = entity->isContainer();
			const char* classname = entity->getKeyValue( "classname" );
			if ( container && Node_getTraversable( node )->empty() && !string_equal( classname, "worldspawn" ) ) {
				problem = "Entity " + std::to_string( m_entities.size() ) + " (" + classname
				          + ") has no brushes and would be dropped when saving. Add a brush or remove the group.";
				return false;
			}
			m_entities.emplace_back();
			CopyProperties copy( m_entities.back() );
			entity->forEachKeyValue( copy );
			return container;
		}
		if ( Node_isPatch( node ) ) {
			problem = "Curved patches cannot be exported. Convert the patch to brushes first.";
		}
		else if ( Node_isBrush( node ) ) {
			if ( !Node_getEntity( m_path.parent() ) ) {
				problem = "A brush must belong directly to a map entity.";
				return false;
			}
			scene::Instance* instance = GlobalSceneGraph().find( m_path );
			if ( !instance ) {
				problem = "The brush has no evaluated scene instance.";
				return false;
			}
			m_entities.back().brushes.push_back( instance );
		}
		return false;
	}
	void post( scene::Node& ) const override {
		m_path.pop();
	}
};
}

bool collectScene( Scene& entities, GError** error ){
	scene::Node& root = GlobalSceneGraph().root();
	MapWalker walker( entities, root );
	Node_getTraversable( root )->traverse( walker );
	if ( !walker.problem.empty() ) {
		g_set_error_literal( error, g_quark_from_static_string( "neoradiant" ), 1, walker.problem.c_str() );
		return false;
	}
	return true;
}
}
