target_sources(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cc
)
add_subdirectory(adk_ipc)
add_subdirectory(utils)
add_subdirectory(iot)
