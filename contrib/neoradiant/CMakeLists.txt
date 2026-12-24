radiant_plugin(neoradiant
        plugin.cpp
        Scene.cpp Scene.h
        BrushGeometry.cpp BrushGeometry.h
        )

target_link_libraries(neoradiant PRIVATE uilib)
