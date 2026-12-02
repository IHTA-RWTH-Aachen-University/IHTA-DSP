cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

include (FetchContent)
FetchContent_Declare (
	IHTACMakeCommon
	GIT_REPOSITORY https://github.com/IHTA-RWTH-Aachen-University/IHTACMakeCommon.git
	GIT_TAG main
)
FetchContent_MakeAvailable (IHTACMakeCommon)

project (
	IHTA_DSP
	LANGUAGES CXX C
	VERSION 0.2.0
)

init_project ()

include (cmake/SystemLink.cmake)

# ---Options---

# Shared libs switch
option (BUILD_SHARED_LIBS "Build shared libraries" ON)

option (DEVELOPER_MODE "Enable developer mode (extra warnings, testing, ...)" ON)

# ---End: Options---

add_subdirectory (external_libs)

ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES src/IHTA/DSP/ihta_dsp.cpp include/IHTA/DSP/ihta_dsp.hpp src/IHTA/DSP/ihta_dsp_functions.cpp
			include/IHTA/DSP/ihta_ndaudio.hpp src/IHTA/DSP/spatialization/ihta_spatialization.cpp
	NAMESPACE IHTA
	IDE_FOLDER IHTA_DSP
	OUT_LIB LIB_TARGET
	OUT_TEST TEST_TARGET
	TEST_SOURCES tests/ihta_dsp_functions_test.cpp tests/ihta_ndaudio_test.cpp tests/ihta_processor_test.cpp
				 tests/ihta_dsp_utils_test.cpp tests/ihta_ambisonics_test.cpp tests/ihta_ndaudio_func_test.cpp tests/ihta_biquad_test.cpp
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

generate_data_structures (
	${PROJECT_NAME}
	DEV_MODE
	${DEVELOPER_MODE}
	IDL_FILE
	idl/configs.webidl
	AUTHOR_NAME
	"Pascal Palenda"
	AUTHOR_MAIL
	"ppa@akustik.rwth-aachen.de"
	NAMESPACE
	"IHTA::DSP"
	LICENCE
	"Apache License 2.0"
	OUTPUT_HEADER_DIR
	"include/IHTA/DSP"
	OUTPUT_CPP
	"configs.hpp"
	IN_SOURCE_PATH
	${CMAKE_CURRENT_SOURCE_DIR}
	USE_IN_SOURCE
	TRUE
)

target_link_system_libraries (
	${LIB_TARGET}
	PUBLIC
	poly-scribe::poly-scribe
	PRIVATE
	saf_example_ambi_enc
	saf
	$<BUILD_INTERFACE:IHTA_BLAS>
	IHTA::IHTAFFT
)

if (DEVELOPER_MODE)
	target_compile_definitions (${TEST_TARGET} PRIVATE TEST_RESOURCES="${CMAKE_CURRENT_LIST_DIR}/tests/")
endif ()

if (WIN32)
	# OpenBLAS is downloaded and imported by external_libs/CMakeLists.txt.
	add_custom_command (
		TARGET ${LIB_TARGET}
		POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:OpenBLAS> $<TARGET_FILE_DIR:${LIB_TARGET}>
		COMMENT "Copying OpenBLAS dll to binary dir"
	)
endif ()

packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	DEPENDENCIES ""
	COMPATIBILITY ExactVersion
	NAMESPACE IHTA
	DISABLE_VERSION_SUFFIX YES
	VERSION_HEADER "IHTA_DSP_version.h"
	EXPORT_HEADER "IHTA_DSP_export.h"
)

target_include_directories (${LIB_TARGET} PUBLIC "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/PackageProjectInclude>")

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
