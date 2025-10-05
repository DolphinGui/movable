project(
  'movable',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++14'],
)

dependencies = [
  dependency('doctest')
]


test_exe = executable(
  'move_test',
  'movable_test.cpp',
  dependencies : dependencies,
)
test('move_composition', test_exe)

# Make this library usable as a Meson subproject.
movable_dep = declare_dependency(
  include_directories : include_directories('.'),
)

meson.override_dependency('movable', movable_dep)

# Make this library usable from the system's
# package manager.
install_headers('movable.hpp', subdir : 'movable')

pkg_mod = import('pkgconfig')
pkg_mod.generate(
  name: 'movable',
  description : 'Move constructors via composition.',
  subdirs : 'movable',
)
