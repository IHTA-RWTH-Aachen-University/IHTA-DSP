if (NOT TARGET IHTAUtilityLibs)
	CPMAddPackage (
		NAME IHTAUtilityLibs
		GIT_REPOSITORY https://github.com/IHTA-RWTH-Aachen-University/IHTAUtilityLibs.git
		GIT_TAG develop
	)
endif ()

CPMAddPackage (
	NAME poly-scribe
	GITHUB_REPOSITORY pingelit/poly-scribe
	GIT_TAG v1.1.0
)

if (WIN32)
	CPMAddPackage (
		NAME OpenBLAS
		URL https://github.com/OpenMathLib/OpenBLAS/releases/download/v0.3.30/OpenBLAS-0.3.30-x64.zip
		DOWNLOAD_ONLY TRUE
	)

	add_library (OpenBLAS SHARED IMPORTED GLOBAL)
	set_target_properties (
		OpenBLAS
		PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${OpenBLAS_SOURCE_DIR}/include"
				   IMPORTED_LOCATION "${OpenBLAS_SOURCE_DIR}/bin/libopenblas.dll"
				   IMPORTED_IMPLIB "${OpenBLAS_SOURCE_DIR}/lib/libopenblas.lib"
	)

	add_library (IHTA_BLAS INTERFACE)
	target_link_libraries (IHTA_BLAS INTERFACE OpenBLAS)

	# Set these variables to empty strings so that SAF does not configure a second BLAS. The selected implementation is
	# linked to SAF and the project through IHTA_BLAS.
	set (OPENBLAS_LIBRARY "")
	set (OPENBLAS_HEADER_PATH "")
	set (LAPACKE_LIBRARY "")
else ()
	# BLA_VENDOR may be set by the caller (for example "Apple", "OpenBLAS", "Intel10_64lp", or "Generic"). Otherwise
	# CMake uses the system default.
	set (
		BLA_VENDOR
		""
		CACHE STRING "Preferred BLAS/LAPACK implementation"
	)
	find_package (BLAS REQUIRED)
	find_package (LAPACK REQUIRED)

	find_library (
		LAPACKE_LIBRARY
		NAMES lapacke
		HINTS /usr/lib/x86_64-linux-gnu /usr/lib/aarch64-linux-gnu /usr/lib/arm-linux-gnueabihf
	)
	if (NOT LAPACKE_LIBRARY)
		message (FATAL_ERROR "LAPACKE library not found. Please install the LAPACKE development package.")
	endif ()

	find_path (
		OPENBLAS_HEADER_PATH
		NAMES cblas.h
		HINTS /usr/include/openblas /usr/local/include/openblas
	)
	if (NOT OPENBLAS_HEADER_PATH)
		message (FATAL_ERROR "Could not find cblas.h (OPENBLAS_HEADER_PATH).")
	endif ()

	add_library (IHTA_BLAS INTERFACE)
	target_link_libraries (IHTA_BLAS INTERFACE BLAS::BLAS LAPACK::LAPACK "${LAPACKE_LIBRARY}")
	target_include_directories (IHTA_BLAS INTERFACE "${OPENBLAS_HEADER_PATH}")

	message (STATUS "OPENBLAS_HEADER_PATH: ${OPENBLAS_HEADER_PATH}")
	message (STATUS "Using BLAS: ${BLAS_LIBRARIES}")
	message (STATUS "Using LAPACK: ${LAPACK_LIBRARIES}")
	message (STATUS "Using LAPACKE: ${LAPACKE_LIBRARY}")
endif ()

CPMAddPackage (
	NAME SAF
	GITHUB_REPOSITORY leomccormack/Spatial_Audio_Framework
	VERSION 1.3.3
	OPTIONS "BUILD_SHARED_LIBS OFF"
			"SAF_BUILD_TESTS OFF"
			"SAF_BUILD_EXAMPLES ON"
			"SAF_USE_FFTW OFF" # switch FFTW to OFF, because SAF cannot handle FFTW on windows.
			"SAF_PERFORMANCE_LIB SAF_USE_OPEN_BLAS_AND_LAPACKE"
			"saf_example_list ambi_enc"
)

if (SAF_ADDED)
	if (WIN32)
		target_link_libraries (saf PUBLIC $<BUILD_INTERFACE:IHTA_BLAS>)
		target_link_libraries (saf_example_ambi_enc PUBLIC $<BUILD_INTERFACE:IHTA_BLAS>)
	endif ()

	set_target_properties (saf saf_example_ambi_enc PROPERTIES FOLDER external_libs/saf)

	# I'm getting C1001 Internal Compiler Error when compiling SAF with optimizations on. Disabling optimizations seems
	# to fix the issue.
	if (MSVC)
		target_compile_options (saf PRIVATE "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:/O1>")
		target_compile_options (saf_example_ambi_enc PRIVATE "$<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:/O1>")
	endif ()
endif ()
