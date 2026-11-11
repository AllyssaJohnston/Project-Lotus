# Windows stand-in for CMake's FindPkgConfig.
# SDL and FreeType call find_package(PkgConfig) / include(FindPkgConfig) while
# looking for optional Unix libraries. There is no pkg-config on this build,
# and the real module prints "Could NOT find PkgConfig" for that miss.
# This file is found first via CMAKE_MODULE_PATH and stays quiet.

set(PkgConfig_FOUND FALSE)
set(PKG_CONFIG_FOUND FALSE)

macro(pkg_check_modules _prefix)
	if("REQUIRED" IN_LIST ARGV)
		message(FATAL_ERROR "pkg-config is not available, and a dependency required it (${_prefix}).")
	endif()
endmacro()

macro(pkg_search_module _prefix)
	if("REQUIRED" IN_LIST ARGV)
		message(FATAL_ERROR "pkg-config is not available, and a dependency required it (${_prefix}).")
	endif()
endmacro()

macro(pkg_get_variable _var)
endmacro()
