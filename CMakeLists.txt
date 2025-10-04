cmake_minimum_required(VERSION 3.26...3.31.6)

project(SagardoEngine VERSION 0.0.1 LANGUAGES C CXX)

# ---------- Global ----------
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Static libs may be linked into shared/lib later (plugins), keep PIC on
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_EDITOR "Build the Editor executable" ON)
option(BUILD_PLAYER "Build the Player executable" ON)
option(BUILD_TESTING "Enable building tests (CTest)" ON)


if(BUILD_TESTING)
  include(CTest)
endif()

add_subdirectory(external EXCLUDE_FROM_ALL) # third-party
add_subdirectory(src)                       # engine + apps

add_executable(${PROJECT_NAME}.Main 
        src/main.cpp)

#target_compile_features(${PROJECT_NAME}.Main PRIVATE cxx_std_26)
target_link_libraries(${PROJECT_NAME}.Main PUBLIC ${PROJECT_NAME})

# Copy assets
# Copy assets beside the exe
add_custom_command(TARGET ${PROJECT_NAME}.Main POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/src/res"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}.Main>/res"
)
if(NOT GLAD_CUSTOM_OUTPUT)
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/build/bin/debug/")
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/build/bin/release/")
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_SOURCE_DIR}/build/bin/MinSizeRel/")
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_SOURCE_DIR}/build/bin/RelWithDebInfo/")
else()
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${GLAD_CUSTOM_OUTPUT_DEBUG}")
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${GLAD_CUSTOM_OUTPUT_RELEASE}")
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL "${GLAD_CUSTOM_OUTPUT_MINSIZEREL}")
  set_target_properties(${PROJECT_NAME}.Main  PROPERTIES ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO "${GLAD_CUSTOM_OUTPUT_RELWITHDEBINFO}")
endif()