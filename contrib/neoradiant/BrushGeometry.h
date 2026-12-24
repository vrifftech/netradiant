#pragma once

#include "generic/vector.h"
#include <glib.h>
#include <string>
#include <vector>

namespace scene { class Instance; }

namespace neoradiant
{
struct Corner
{
	Vector3 position;
	Vector2 uv;
};

struct Polygon
{
	std::size_t face;
	std::string material;
	int contentFlags, surfaceFlags, value;
	unsigned int shaderFlags;
	bool render;
	Vector3 normal;
	std::vector<Corner> corners;
};

using BrushGeometry = std::vector<Polygon>;

bool evaluateBrush( scene::Instance& instance, BrushGeometry& polygons, GError** error );
}
