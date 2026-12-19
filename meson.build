project(
  '200-problems',
  'c',
  version: '0.1.0',
  meson_version: '>=1.3.0',
  default_options: [
    'c_std=gnu23',
    'warning_level=2',
    'buildtype=debugoptimized',
  ],
)

common_inc = include_directories('include/')
sources = files('problems/main.c')

unity_inc = include_directories('external/unity/src')

unity = static_library(
  'unity',
  'external/unity/src/unity.c',
  include_directories: unity_inc,
)

unity_dep = declare_dependency(
  link_with: unity,
  include_directories: unity_inc,
)

subdir('problems/sequences')
subdir('problems/searching')

# main executable
executable('algo', sources, include_directories: [common_inc])
