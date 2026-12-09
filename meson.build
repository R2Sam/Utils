project('Utils', ['cpp', 'c'],
	version         : '0.0.1',
	meson_version   : '>=1.3.0',
	default_options : [
		'cpp_std=c++26',
		'c_std=c17',
		'warning_level=3',
		'default_library=static',
	],
)

cpp = meson.get_compiler('cpp')
is_top = not meson.is_subproject()
inc = include_directories('include', 'src')

# ---------------------------------------------------------------------------
# Hardening
# ---------------------------------------------------------------------------
stack_protector = []
foreach flag : ['-fstack-protector-strong', '-fstack-protector-all']
	if cpp.has_argument(flag)
		stack_protector += flag
		break
	endif
endforeach
if stack_protector.length() > 0
	add_project_arguments(stack_protector, language : ['c', 'cpp'])
endif

# ---------------------------------------------------------------------------
# Platform tuning
# ---------------------------------------------------------------------------
if get_option('native')
	native_flag = {
		'x86_64'  : '-march=native',
		'aarch64' : '-mcpu=native',
	}.get(host_machine.cpu_family(), '')
	if native_flag != ''
		add_project_arguments(native_flag, language : ['c', 'cpp'])
	endif
endif

if host_machine.system() == 'windows' and get_option('default_library') == 'static'
	add_project_link_arguments('-static', language : ['c', 'cpp'])
endif

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
openmp_dep = dependency('openmp', required : get_option('enable_openmp'))
catch2_dep = dependency('catch2-with-main',
	fallback : ['catch2', 'catch2_with_main_dep'],
	required : get_option('build_tests'),
)

# ---------------------------------------------------------------------------
# Sources (delegated to src/meson.build)
# ---------------------------------------------------------------------------
subdir('src')

# ---------------------------------------------------------------------------
# Library
# ---------------------------------------------------------------------------
proj_deps = [openmp_dep]

proj_lib = library(meson.project_name() + 'lib', proj_sources,
	include_directories : inc,
	dependencies : [proj_deps],
	gnu_symbol_visibility : 'hidden',
	install : true,
)

proj_dep = declare_dependency(
	link_with : proj_lib,
	include_directories : inc,
	dependencies : [proj_deps],
)

# Export dependency
meson.override_dependency(
    meson.project_name().to_lower(),
    proj_dep,
)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
if is_top and not get_option('build_library')
	exe = executable(meson.project_name(), proj_main_files,
		dependencies : [proj_dep],
		install : true,
		install_dir : 'bin',
	)

	exe_name = meson.project_name() + (host_machine.system() == 'windows' ? '.exe' : '')
	bin_dest = join_paths(meson.project_source_root(), 'bin', exe_name)

	custom_target('copy-exe-to-bin',
	input : exe,
	output : meson.project_name() + '.bin-copy.stamp',
	command : [find_program('install'), '-D', '@INPUT@', bin_dest],
	build_by_default : true,
	build_always_stale : true,
	)
endif

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------

if get_option('build_tests')
	subdir('tests')
endif