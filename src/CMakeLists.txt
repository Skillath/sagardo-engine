# Subprojects
add_subdirectory(Engine)
add_subdirectory(Interop)

if(BUILD_TESTING)
    add_subdirectory(Engine.Tests)
endif()

if(BUILD_PLAYER)
    add_subdirectory(Player)
endif()