#include "igeometryexport.h"
#include "iscenegraph.h"
#include "modulesystem/singletonmodule.h"
#include "typesystem.h"

namespace
{
class NeoRadiantModule : public TypeSystemRef
{
	GeometryExporter m_exporter{};
public:
	using Type = GeometryExporter;
	STRING_CONSTANT( Name, "neoradiant" );

	Type* getTable(){
		return &m_exporter;
	}
};

SingletonModule<NeoRadiantModule, GlobalSceneGraphModuleRef> module;
}

extern "C" void RADIANT_DLLEXPORT Radiant_RegisterModules( ModuleServer& server ){
	initialiseModule( server );
	module.selfRegister();
}
