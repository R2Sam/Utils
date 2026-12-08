include(FetchContent)

# ---------------------------------------------------------------------
# Catch2 v3 via FetchContent
# ---------------------------------------------------------------------
set(CATCH_INSTALL_DOCS   OFF CACHE BOOL "" FORCE)
set(CATCH_INSTALL_EXTRAS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
	Catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG        v3.7.1
	GIT_SHALLOW    TRUE
	SYSTEM
	EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(Catch2)

# ---------------------------------------------------------------------
# Test executable
# ---------------------------------------------------------------------
add_executable(${PROJECT_NAME}Tests
	VectorsTests.cpp
	MatrixTests.cpp
)

target_link_libraries(${PROJECT_NAME}Tests PRIVATE
	${PROJECT_NAME}::${PROJECT_NAME}
	Catch2::Catch2WithMain
)

# Apply the same warning baseline as the library. `project_enable_warnings`
# is a global function (CMake functions always are), so it works here even
# though it was defined in the root's CompilerWarnings.cmake.
project_enable_warnings(${PROJECT_NAME}Tests)

set_target_properties(${PROJECT_NAME}Tests PROPERTIES
	RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# ---------------------------------------------------------------------
# CTest discovery
# ---------------------------------------------------------------------
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(${PROJECT_NAME}Tests)