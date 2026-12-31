project('marker_2026', 'c', version : '2.2.1', default_options : ['c_std=c11', 'warning_level=1'])

c = meson.get_compiler('c')
deps = [dependency('threads')]

executable('marker_2026', 'bin/main.c', 'src/options.c', dependencies : deps, install : true)
