cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

include (FetchContent)
FetchContent_Declare (
	IHTACMakeCommon
	GIT_REPOSITORY https://git.rwth-aachen.de/ihta/cmake/ihtacmakecommon.git
	GIT_TAG main
)
FetchContent_MakeAvailable (IHTACMakeCommon)

project (
	IHTA_DSP
	LANGUAGES CXX C
	VERSION 0.0.0
)

init_project ()

include (cmake/SystemLink.cmake)

# ---Options---

# Shared libs switch
option (BUILD_SHARED_LIBS "Build shared libraries" ON)

option (DEVELOPER_MODE "Enable developer mode (extra warnings, testing, ...)" ON)

# ---End: Options---

ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES src/IHTA/DSP/ihta_dsp.cpp include/IHTA/DSP/ihta_dsp.hpp
	NAMESPACE IHTA
	IDE_FOLDER IHTA_DSP
	OUT_LIB LIB_TARGET
	# TEST_SOURCES test/logger_registry_test.cpp
	ADD_UNIT_TEST ${DEVELOPER_MODE}
)

if (DEVELOPER_MODE)
	if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
		target_compile_options (${LIB_TARGET} PRIVATE -Wall -Wextra -Werror)
	elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
		target_compile_options (${LIB_TARGET} PRIVATE -Wall -Wextra -Werror)
	elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
		target_compile_options (${LIB_TARGET} PRIVATE /W4 /WX)
	endif ()
endif ()

# --- Documentation ---

set (DOXY_THEME ${IHTA_CMAKE_COMMON_DOCSTYLE_LANDED})
if (DOXYGEN_FOUND)
	option (DOXYGEN_RWTH_THEME "Use RWTH theme for doxygen doc" OFF)
	option (DOXYGEN_ADD_DEV_DOC "Add the development documentation to doxygen doc" OFF)

	list (APPEND doc_folder doc)

	if (DOXYGEN_RWTH_THEME)
		set (DOXY_THEME ${IHTA_CMAKE_COMMON_DOCSTYLE_RWTH})
	endif ()

	build_doc (
		NAME IHTA_DSP_doc
		ADD_DEV_SECTION ${DOXYGEN_ADD_DEV_DOC}
		README_MAINPAGE ${CMAKE_CURRENT_SOURCE_DIR}/README.md
		COLOR_STYLE ${DOXY_THEME}
		SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src
	)
endif ()
