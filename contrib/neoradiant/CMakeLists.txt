radiant_plugin(neoradiant
        plugin.cpp
        Scene.cpp Scene.h
        )

target_link_libraries(neoradiant PRIVATE uilib)
