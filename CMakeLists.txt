# LotusAdventureC
#
# Generates a Visual Studio solution with four configurations:
#   Debug   - unoptimized, debug runtime, debug symbols
#   Profile - Release optimizations, frame pointers, full PDBs, no identical-function
#             folding, and PIX CPU ranges in the update loop
#   Release - full optimization
#   Demo    - same flags as Release, and the game is compiled with DEMO=1
#
# From the repo root, generate a solution for the Visual Studio you have:
#   BuildProjectFiles.bat 2022     cmake-build-2022\LotusAdventureC.sln
#   BuildProjectFiles.bat 2026     cmake-build-2026\LotusAdventureC.slnx
#   BuildProjectFiles.bat          newest installed of those two
# The same choices are CMake presets: cmake --preset vs2022 or cmake --preset vs2026.
# Visual Studio 2026 needs CMake 4.2 or newer. Visual Studio 2022 works on CMake 3.24 or newer.
#
# Libraries land in bin\<platform>-<config>\.
# LotusAdventureC.exe and LotusAdventureC.Tests.exe land in Build\<platform>-<config>\.
# The game target copies SDL3.dll, ArtFiles, fonts, and Audio next to the exe.

cmake_minimum_required(VERSION 3.24)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
	message(FATAL_ERROR
		"Out-of-source build required. From the repo root run one of:\n"
		"  cmake --preset vs2022\n"
		"  cmake --preset vs2026")
endif()

# Must be set before project() so the compiler-flag variables for Profile and Demo are created.
if(CMAKE_GENERATOR MATCHES "Visual Studio|Xcode|Multi-Config")
	set(CMAKE_CONFIGURATION_TYPES "Debug;Profile;Release;Demo" CACHE STRING "Build configurations" FORCE)
endif()

if(NOT CMAKE_MSVC_RUNTIME_LIBRARY)
	# Debug uses the debug DLL runtime. Profile, Release, and Demo use the release DLL runtime.
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

project(LotusAdventureC LANGUAGES C CXX)

if(NOT WIN32)
	message(FATAL_ERROR "LotusAdventureC builds for Windows.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Debug, Profile, Release, or Demo" FORCE)
endif()
if(DEFINED CMAKE_BUILD_TYPE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Profile Release Demo)
endif()

# Imported packages that only ship Debug/Release should use Release for these two.
set(CMAKE_MAP_IMPORTED_CONFIG_PROFILE Release CACHE STRING "" FORCE)
set(CMAKE_MAP_IMPORTED_CONFIG_DEMO Release CACHE STRING "" FORCE)

if(MSVC)
	# Bring Release in line with the existing vcxproj: intrinsics, function-level linking,
	# a PDB, and the usual release linker folding. Done once so reconfigure does not stack flags.
	if(NOT CMAKE_CXX_FLAGS_RELEASE MATCHES "/Gy")
		set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Oi /Gy" CACHE STRING
			"Flags used by the CXX compiler during RELEASE builds." FORCE)
		set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} /Oi /Gy" CACHE STRING
			"Flags used by the C compiler during RELEASE builds." FORCE)
	endif()
	if(NOT CMAKE_EXE_LINKER_FLAGS_RELEASE MATCHES "/OPT:REF")
		foreach(kind EXE SHARED MODULE)
			set(CMAKE_${kind}_LINKER_FLAGS_RELEASE "${CMAKE_${kind}_LINKER_FLAGS_RELEASE} /DEBUG /OPT:REF /OPT:ICF" CACHE STRING
				"Flags used by the ${kind} linker during RELEASE builds." FORCE)
		endforeach()
	endif()

	# Demo uses the Release flag set. DEMO=1 is added on the game targets, not here,
	# so SDL and the other libraries stay identical between Release and Demo.
	# Profile keeps those optimizations, then changes the linker settings that hide
	# functions from samplers: full PDBs, and no identical COMDAT folding (/OPT:NOICF).
	# /Oy- keeps frame pointers so VTune and Nsight can walk optimized stacks.
	foreach(lang C CXX)
		set(CMAKE_${lang}_FLAGS_DEMO "${CMAKE_${lang}_FLAGS_RELEASE}" CACHE STRING
			"Flags used by the ${lang} compiler during DEMO builds." FORCE)
		set(CMAKE_${lang}_FLAGS_PROFILE "${CMAKE_${lang}_FLAGS_RELEASE} /Zi /Oy-" CACHE STRING
			"Flags used by the ${lang} compiler during PROFILE builds." FORCE)
	endforeach()
	foreach(kind EXE SHARED MODULE STATIC)
		set(CMAKE_${kind}_LINKER_FLAGS_DEMO "${CMAKE_${kind}_LINKER_FLAGS_RELEASE}" CACHE STRING
			"Flags used by the ${kind} linker during DEMO builds." FORCE)
	endforeach()
	foreach(kind EXE SHARED MODULE)
		set(profile_link_flags "${CMAKE_${kind}_LINKER_FLAGS_RELEASE}")
		string(REPLACE "/OPT:ICF" "/OPT:NOICF" profile_link_flags "${profile_link_flags}")
		string(REPLACE "/DEBUG" "/DEBUG:FULL" profile_link_flags "${profile_link_flags}")
		set(CMAKE_${kind}_LINKER_FLAGS_PROFILE "${profile_link_flags}" CACHE STRING
			"Flags used by the ${kind} linker during PROFILE builds." FORCE)
	endforeach()
	set(CMAKE_STATIC_LINKER_FLAGS_PROFILE "${CMAKE_STATIC_LINKER_FLAGS_RELEASE}" CACHE STRING
		"Flags used by the static linker during PROFILE builds." FORCE)
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
	set(LOTUS_PLATFORM "x64")
else()
	set(LOTUS_PLATFORM "Win32")
endif()

# Per-config directories. A generator expression in the base path makes the
# Visual Studio generator append $(Configuration) a second time, so list each one.
foreach(config Debug Profile Release Demo)
	string(TOUPPER "${config}" config_up)
	set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${config_up} "${CMAKE_SOURCE_DIR}/bin/${LOTUS_PLATFORM}-${config}")
	set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${config_up} "${CMAKE_SOURCE_DIR}/bin/${LOTUS_PLATFORM}-${config}")
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config_up} "${CMAKE_SOURCE_DIR}/bin/${LOTUS_PLATFORM}-${config}")
endforeach()

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# Vendored SDL, FreeType, and HarfBuzz still call cmake_minimum_required() with a
# version below 3.5, which CMake 4 rejects. Let those projects configure.
if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0")
	set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif()

# SDL and FreeType probe for pkg-config, a Unix package helper this build does not use.
# Point CMake at cmake/FindPkgConfig.cmake so that probe stays quiet.
list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
set(CMAKE_DISABLE_FIND_PACKAGE_PkgConfig TRUE)

# SDL3.dll, matching the existing x64 project. SDL_ttf is static and links vendored FreeType and HarfBuzz.
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)

set(CMAKE_FOLDER "SDKs")
add_subdirectory(SDKs/SDL)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL3TTF_VENDORED ON CACHE BOOL "" FORCE)
set(SDL3TTF_HARFBUZZ ON CACHE BOOL "" FORCE)
set(SDL3TTF_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL3TTF_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(SDKs/SDL_ttf)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(SDKs/googletest)

# Box2D 3.2.0, https://github.com/erincatto/box2d/releases/tag/v3.2.0
# Added as a subdirectory, so the samples, benchmarks, and unit tests stay out.
# Validation checks compile in and run in builds that do not define NDEBUG.
set(BOX2D_VALIDATE ON)
add_subdirectory(SDKs/box2d)
set(CMAKE_FOLDER "")

if(NOT TARGET SDL3::SDL3)
	message(FATAL_ERROR "SDL3::SDL3 was not created. Expected the shared SDL3 target.")
endif()
if(NOT TARGET SDL3_ttf::SDL3_ttf)
	message(FATAL_ERROR "SDL3_ttf::SDL3_ttf was not created.")
endif()
if(NOT TARGET box2d::box2d)
	message(FATAL_ERROR "box2d::box2d was not created.")
endif()

# Sources live in subfolders of src. Includes use the header file name, so each
# subfolder is on the include path. main.cpp belongs to the executable, not the library.
file(GLOB_RECURSE lotus_lib_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE lotus_lib_headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h")
list(REMOVE_ITEM lotus_lib_sources "${CMAKE_CURRENT_SOURCE_DIR}/src/Lotus/main.cpp")

file(GLOB lotus_src_children CONFIGURE_DEPENDS LIST_DIRECTORIES true "${CMAKE_CURRENT_SOURCE_DIR}/src/*")
set(lotus_src_include_dirs "${CMAKE_CURRENT_SOURCE_DIR}/src")
foreach(child ${lotus_src_children})
	if(IS_DIRECTORY "${child}")
		list(APPEND lotus_src_include_dirs "${child}")
	endif()
endforeach()

file(GLOB lotus_test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
file(GLOB lotus_test_headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.h")

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src" PREFIX "src" FILES ${lotus_lib_sources} ${lotus_lib_headers})
source_group("tests" FILES ${lotus_test_sources} ${lotus_test_headers})

# Compile definitions and warnings shared by the game library, the exe, and the tests.
add_library(lotus_build_options INTERFACE)
target_include_directories(lotus_build_options INTERFACE
	${lotus_src_include_dirs}
	"${CMAKE_CURRENT_SOURCE_DIR}/SDKs/googletest/googletest/include"
)
target_compile_definitions(lotus_build_options INTERFACE
	NOMINMAX
	$<$<CONFIG:Demo>:DEMO=1>
	$<$<NOT:$<CONFIG:Demo>>:DEMO=0>
	$<$<CONFIG:Profile>:USE_PIX>
)
if(MSVC)
	target_compile_options(lotus_build_options INTERFACE /W3 /sdl /permissive- /utf-8)
endif()

if(LOTUS_PLATFORM STREQUAL "x64")
	add_library(WinPixEventRuntime SHARED IMPORTED)
	set(LOTUS_PIX_IMPLIB "${CMAKE_CURRENT_SOURCE_DIR}/SDKs/WinPixEventRuntime/bin/x64/WinPixEventRuntime.lib")
	set(LOTUS_PIX_DLL "${CMAKE_CURRENT_SOURCE_DIR}/SDKs/WinPixEventRuntime/bin/x64/WinPixEventRuntime.dll")
	set_target_properties(WinPixEventRuntime PROPERTIES
		INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/SDKs/WinPixEventRuntime/include"
	)
	foreach(config Debug Profile Release Demo)
		string(TOUPPER "${config}" config_up)
		set_target_properties(WinPixEventRuntime PROPERTIES
			IMPORTED_IMPLIB_${config_up} "${LOTUS_PIX_IMPLIB}"
			IMPORTED_LOCATION_${config_up} "${LOTUS_PIX_DLL}"
		)
	endforeach()
endif()

add_library(LotusAdventureC.Lib STATIC ${lotus_lib_sources} ${lotus_lib_headers})
target_link_libraries(LotusAdventureC.Lib PUBLIC
	lotus_build_options
	SDL3::SDL3
	SDL3_ttf::SDL3_ttf
	box2d::box2d
	$<$<CONFIG:Profile>:WinPixEventRuntime>
)

add_executable(LotusAdventureC src/Lotus/main.cpp)
if(MSVC)
	target_sources(LotusAdventureC PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/Lotus/lotusAdventure.manifest")
endif()
# The static library keeps process-lifetime objects. Pull every object in so those constructors run.
target_link_libraries(LotusAdventureC PRIVATE
	"$<LINK_LIBRARY:WHOLE_ARCHIVE,LotusAdventureC.Lib>"
)

add_executable(LotusAdventureC.Tests ${lotus_test_sources} ${lotus_test_headers})
target_include_directories(LotusAdventureC.Tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
target_compile_definitions(LotusAdventureC.Tests PRIVATE SDL_MAIN_HANDLED)
target_link_libraries(LotusAdventureC.Tests PRIVATE
	LotusAdventureC.Lib
	GTest::gtest_main
)

# Whole-program optimization matches the existing Release projects. Profile leaves it
# off: link-time inlining erases the function boundaries VTune, PIX, and Nsight sample.
foreach(game_target LotusAdventureC.Lib LotusAdventureC LotusAdventureC.Tests)
	set_target_properties(${game_target} PROPERTIES
		INTERPROCEDURAL_OPTIMIZATION_PROFILE FALSE
		INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
		INTERPROCEDURAL_OPTIMIZATION_DEMO TRUE
	)
endforeach()

# The exe and the tests run out of Build\<platform>-<config>, same as StageBuild.targets.
function(lotus_use_stage_dir target_name)
	foreach(config Debug Profile Release Demo)
		string(TOUPPER "${config}" config_up)
		set_target_properties(${target_name} PROPERTIES
			RUNTIME_OUTPUT_DIRECTORY_${config_up} "${CMAKE_SOURCE_DIR}/Build/${LOTUS_PLATFORM}-${config}"
		)
	endforeach()
	set_target_properties(${target_name} PROPERTIES
		VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/Build/${LOTUS_PLATFORM}-$(Configuration)"
	)
endfunction()

# Copy SDL3.dll next to an executable. The game also gets ArtFiles, fonts, and Audio.
function(lotus_stage_runtime target_name stage_content)
	add_custom_command(TARGET ${target_name} POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${target_name}>"
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			"$<TARGET_FILE:SDL3::SDL3>"
			"$<TARGET_FILE_DIR:${target_name}>"
		COMMENT "Copying SDL3.dll next to ${target_name}"
		VERBATIM
	)
	if(TARGET WinPixEventRuntime)
		add_custom_command(TARGET ${target_name} POST_BUILD
			COMMAND ${CMAKE_COMMAND}
				-DCONFIG=$<CONFIG>
				-DSRC=$<TARGET_FILE:WinPixEventRuntime>
				-DDST=$<TARGET_FILE_DIR:${target_name}>
				-P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/copy_pix_runtime.cmake"
			COMMENT "Copying WinPixEventRuntime.dll next to ${target_name}"
			VERBATIM
		)
	endif()
	if(stage_content)
		if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.26")
			set(copy_dir copy_directory_if_different)
		else()
			set(copy_dir copy_directory)
		endif()
		add_custom_command(TARGET ${target_name} POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E ${copy_dir}
				"${CMAKE_SOURCE_DIR}/ArtFiles"
				"$<TARGET_FILE_DIR:${target_name}>/ArtFiles"
			COMMAND ${CMAKE_COMMAND} -E ${copy_dir}
				"${CMAKE_SOURCE_DIR}/fonts"
				"$<TARGET_FILE_DIR:${target_name}>/fonts"
			COMMAND ${CMAKE_COMMAND} -E ${copy_dir}
				"${CMAKE_SOURCE_DIR}/Audio"
				"$<TARGET_FILE_DIR:${target_name}>/Audio"
			COMMENT "Staging ArtFiles, fonts, and Audio next to ${target_name}"
			VERBATIM
		)
	endif()
endfunction()

lotus_use_stage_dir(LotusAdventureC)
lotus_use_stage_dir(LotusAdventureC.Tests)
lotus_stage_runtime(LotusAdventureC TRUE)
lotus_stage_runtime(LotusAdventureC.Tests FALSE)

set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT LotusAdventureC)

message(STATUS "LotusAdventureC generator: ${CMAKE_GENERATOR}")
message(STATUS "LotusAdventureC configurations: Debug, Profile, Release, Demo")
message(STATUS "Demo matches Release and compiles the game with DEMO=1")
