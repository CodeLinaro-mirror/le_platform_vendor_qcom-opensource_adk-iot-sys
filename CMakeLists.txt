cmake_minimum_required(VERSION 3.1)

# C needed to find Threads with cmake 3.3 (not needed with 3.5+)
project(iotsys LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(GNUInstallDirs)

set(IOTSYS_CONFIG_FILENAME "" CACHE STRING "Default config file. If not set, 'iotsys.db' in the same location as the binary will be used")

# !! Thread detection must be done before adding the asan parameters.
# pthread detection doesn't work correctly with "-fsanitize=address" because
# libasan provides its own (but incomplete) pthread implementation (GCC 5.4.0
# at least).
find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(IOTIVITY REQUIRED iotivity)

pkg_check_modules(DBUSCPP dbus-cpp>=5.0 REQUIRED)

find_library(ADK_IPC_LIB adk-ipc)
if (NOT ADK_IPC_LIB)
    message(FATAL_ERROR "adk-ipc library not found")
endif()
find_path(ADK_IPC_INCLUDE adk/ipc)
if (NOT ADK_IPC_INCLUDE)
    message(FATAL_ERROR "adk-ipc headers not found")
endif()
find_library(ADK_CONFIG_LIB adk-config)
if (NOT ADK_CONFIG_LIB)
    message(FATAL_ERROR "adk-config library not found")
endif()
find_path(ADK_CONFIG_INCLUDE adk/config)
if (NOT ADK_CONFIG_INCLUDE)
    message(FATAL_ERROR "adk-config headers not found")
endif()

add_compile_options(-Wall -Wextra)

option(ENABLE_CODE_COVERAGE "Enable code coverage" OFF)
if (ENABLE_CODE_COVERAGE)
    add_compile_options(-O0 --coverage)
    link_libraries(--coverage)
endif()

option(ENABLE_ASAN "Enable address sanitizer" OFF)
if (ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    link_libraries(-fsanitize=address)
endif()

link_libraries("-Wl,--as-needed")


# Create extra variables for convience to distinguish between the "object
# library" and the executable
set(PROJECT_LIBNAME lib${PROJECT_NAME})

add_definitions(-DIOTSYS_DB_PATH="/data/${PROJECT_NAME}.db")

# Create the "object library" and executable (without sources yet)
add_library(${PROJECT_LIBNAME} OBJECT "")

add_executable(${PROJECT_NAME} $<TARGET_OBJECTS:${PROJECT_LIBNAME}>)
install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR})

target_include_directories(${PROJECT_LIBNAME} PUBLIC
    src
    ${ADK_IPC_INCLUDE}
    ${ADK_CONFIG_INCLUDE}
    )
target_include_directories(${PROJECT_LIBNAME} SYSTEM PUBLIC
    ${DBUSCPP_INCLUDE_DIRS}
    ${IOTIVITY_INCLUDE_DIRS}
    )
target_include_directories(${PROJECT_NAME} PRIVATE $<TARGET_PROPERTY:${PROJECT_LIBNAME},INCLUDE_DIRECTORIES>)

set(PROJECT_LIBNAME_LDFLAGS
    ${ADK_IPC_LIB}
    ${ADK_CONFIG_LIB}
    ${DBUSCPP_LDFLAGS}
    ${IOTIVITY_LDFLAGS}
    )

target_compile_options(${PROJECT_LIBNAME} PUBLIC
    ${DBUSCPP_CFLAGS_OTHER}
    )

if (IOTSYS_CONFIG_FILENAME)
    target_compile_definitions(${PROJECT_NAME} PRIVATE -DIOTSYS_CONFIG_FILENAME="${IOTSYS_CONFIG_FILENAME}")
endif()

if (VOICEUI_CONFIG_FILENAME)
    target_compile_definitions(${PROJECT_NAME} PRIVATE -DVOICEUI_CONFIG_FILENAME="${VOICEUI_CONFIG_FILENAME}")
endif()

target_link_libraries(${PROJECT_NAME} ${PROJECT_LIBNAME_LDFLAGS} Threads::Threads)

enable_testing()

# Get the source
add_subdirectory(src)
add_subdirectory(test)
