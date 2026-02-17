CPMAddPackage (
	NAME IHTAUtilityLibs
	GIT_REPOSITORY https://git.rwth-aachen.de/ita/ihtautilitylibs
	GIT_TAG develop
)

CPMAddPackage (
	NAME poly-scribe
	GITHUB_REPOSITORY pingelit/poly-scribe
	GIT_TAG v1.0.0
)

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

# Set these variable to empty strings so that SAF does not complain. We link to OpenBLAS afterwards manually.
set (OPENBLAS_LIBRARY "")
set (OPENBLAS_HEADER_PATH "")
set (LAPACKE_LIBRARY "")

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
	target_link_libraries (saf PRIVATE $<BUILD_INTERFACE:OpenBLAS>)
	target_link_libraries (saf_example_ambi_enc PRIVATE $<BUILD_INTERFACE:OpenBLAS>)

	set_target_properties (saf saf_example_ambi_enc PROPERTIES FOLDER external_libs/saf)

	# I'm getting C1001 Internal Compiler Error when compiling SAF with optimizations on. Disabling optimizations seems
	# to fix the issue.
	get_target_property (SAF_COMPILE_OPTIONS saf COMPILE_OPTIONS)
	if (SAF_COMPILE_OPTIONS)
		foreach (option ${SAF_COMPILE_OPTIONS})
			if (option STREQUAL "/O2")
				target_compile_options (saf PRIVATE /O1)
				target_compile_options (saf_example_ambi_enc PRIVATE /O1)
				message (
					WARNING
						"SAF is being compiled with /O1 instead of /O2 due to an internal compiler error. This may lead to reduced performance."
				)
			endif ()
		endforeach ()
	endif ()
endif ()
