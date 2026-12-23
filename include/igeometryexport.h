#pragma once

#include "generic/constant.h"
#include <glib.h>

struct GeometryExporter
{
	INTEGER_CONSTANT( Version, 1 );
	STRING_CONSTANT( Name, "geometryexport" );

	GBytes* ( *captureScene )( GError** error );
};
