#pragma once

#include <glib.h>
#include <string>
#include <utility>
#include <vector>

namespace scene { class Instance; }

namespace neoradiant
{
struct MapEntity
{
	std::vector<std::pair<std::string, std::string>> properties;
	std::vector<scene::Instance*> brushes;
};

using Scene = std::vector<MapEntity>;

bool collectScene( Scene& entities, GError** error );
}
