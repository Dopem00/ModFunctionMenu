# Mod Function Menu, 1.7.104 port: builds against an alandtse/CommonLibVR checkout (12.1 or newer, Address Library
# format 5 + the AddressLibraryV5 flag SKSE 2.3.x checks), static CRT, SE + AE. The upstream build is kept as
# CMakeLists.upstream.txt / CMakePresets.upstream.json. See README.md, "1.7.104 port".
cmake_minimum_required(VERSION 3.24.0)

project(ccld_ModFunctionMenu VERSION 1.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

set(COMMONLIB_PATH "" CACHE PATH "Path to an alandtse/CommonLibVR checkout, 12.1 or newer")
if(NOT COMMONLIB_PATH)
	message(FATAL_ERROR "Pass -DCOMMONLIB_PATH=<CommonLibVR checkout> (see README.md, 1.7.104 port)")
endif()

set(ENABLE_SKYRIM_SE ON  CACHE BOOL "" FORCE)
set(ENABLE_SKYRIM_AE ON  CACHE BOOL "" FORCE)
set(ENABLE_SKYRIM_VR OFF CACHE BOOL "" FORCE)
set(BUILD_TESTS      OFF CACHE BOOL "" FORCE)
add_subdirectory("${COMMONLIB_PATH}" CommonLibSSE EXCLUDE_FROM_ALL)
include("${COMMONLIB_PATH}/cmake/CommonLibSSE.cmake")

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.rc.in" "${CMAKE_CURRENT_BINARY_DIR}/version.rc" @ONLY)

include(cmake/headerlist.cmake)
include(cmake/sourcelist.cmake)

set(ZLIB_USE_STATIC_LIBS "ON")
find_package(tomlplusplus CONFIG REQUIRED)
find_package(ZLIB REQUIRED)
find_package(PNG REQUIRED)
find_package(Freetype REQUIRED)
find_package(absl CONFIG REQUIRED)

add_commonlibsse_plugin(ccld_ModFunctionMenu
	NAME ccld_ModFunctionMenu
	AUTHOR ccld
	VERSION 1.5.0
	USE_ADDRESS_LIBRARY
	SOURCES ${PROJECT_HEADERS} ${PROJECT_SOURCES} "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
)

target_compile_definitions(ccld_ModFunctionMenu PRIVATE
	_UNICODE NOMINMAX IMGUI_USER_CONFIG=<imconfig_user.h> _SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS)
target_compile_options(ccld_ModFunctionMenu PRIVATE
	/EHsc /permissive- /utf-8 /W3 /Zc:__cplusplus /Zc:preprocessor /external:W0 /Zi)
target_include_directories(ccld_ModFunctionMenu PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/src"
	"${CMAKE_CURRENT_SOURCE_DIR}/vendor"
	"${CMAKE_CURRENT_SOURCE_DIR}/vendor/backends"
	"${CMAKE_CURRENT_SOURCE_DIR}/vendor/misc/freetype")
target_link_libraries(ccld_ModFunctionMenu PRIVATE
	tomlplusplus::tomlplusplus ZLIB::ZLIB PNG::PNG Freetype::Freetype
	absl::cleanup absl::flat_hash_map absl::strings)
target_precompile_headers(ccld_ModFunctionMenu PRIVATE "src/XSEPlugin/PCH.h")
# keep the build machine's folders out of the DLL: source paths relative to the repo, the PDB by file name only
cmake_path(NATIVE_PATH CMAKE_SOURCE_DIR NORMALIZE _src_dir)
cmake_path(NATIVE_PATH COMMONLIB_PATH NORMALIZE _lib_dir)
target_compile_options(ccld_ModFunctionMenu PRIVATE /d1trimfile:${_src_dir} /d1trimfile:${_lib_dir})
target_compile_options(CommonLibSSE PRIVATE /d1trimfile:${_lib_dir})
# ship a .pdb so crash loggers can name our frames
target_link_options(ccld_ModFunctionMenu PRIVATE /DEBUG /OPT:REF /OPT:ICF /PDBALTPATH:%_PDB%)
