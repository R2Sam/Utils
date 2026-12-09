test_sources = files(
	'VectorsTests.cpp',
	'MatrixTests.cpp'
)

test_exe = executable(meson.project_name() + 'Tests', test_sources,
	include_directories : inc,
	dependencies : [proj_dep, catch2_dep],
	install : false,
)

test(meson.project_name() + 'Tests', test_exe)