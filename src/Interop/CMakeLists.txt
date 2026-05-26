set(INTEROP_TARGET SagardoEngine.Interop)

add_library(${INTEROP_TARGET} SHARED
    EngineInterop.cpp
    EngineInterop.h
)

target_link_libraries(${INTEROP_TARGET} PRIVATE SagardoEngine)
target_include_directories(${INTEROP_TARGET} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

set_target_properties(${INTEROP_TARGET} PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/bin/debug/"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/bin/debug/"
)
