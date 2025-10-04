set(PLAYER_TARGET SagardoEngine.Player)

add_executable(${PLAYER_TARGET}
        main.cpp
)
#target_compile_features(${PLAYER_TARGET} PRIVATE cxx_std_26)
target_link_libraries(${PLAYER_TARGET} PRIVATE SagardoEngine)

add_custom_command(TARGET ${PLAYER_TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/src/res"
        "$<TARGET_FILE_DIR:${PLAYER_TARGET}>/res"
)
set_target_properties(${PLAYER_TARGET} PROPERTIES FOLDER "Apps/SagardoPlayer")

if(NOT GLAD_CUSTOM_OUTPUT)
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/build/bin/debug/")
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/build/bin/release/")
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_SOURCE_DIR}/build/bin/MinSizeRel/")
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_SOURCE_DIR}/build/bin/RelWithDebInfo/")
else()
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${GLAD_CUSTOM_OUTPUT_DEBUG}")
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${GLAD_CUSTOM_OUTPUT_RELEASE}")
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${GLAD_CUSTOM_OUTPUT_MINSIZEREL}")
    set_target_properties(${PLAYER_TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${GLAD_CUSTOM_OUTPUT_RELWITHDEBINFO}")
endif()

if(MSVC)
    target_compile_options(${PLAYER_TARGET} PRIVATE /W4 /permissive-)
else()
    target_compile_options(${PLAYER_TARGET}  PRIVATE -Wall -Wextra -Wpedantic)
endif()