project('compat-headers', 'c', version: '1.0.0', license: '0BSD')

inc = include_directories('include')
compat_headers_dep = declare_dependency(include_directories: inc)

meson.override_dependency('compat-headers', compat_headers_dep)
