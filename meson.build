project('fsteg', 'cpp', default_options: ['cpp_std=c++23'], version: '0.0.1')

deps = []

incdir = include_directories('include')

sources = []
sources += 'src/fsteg.cpp'
sources += 'src/opts.cpp'
sources += 'src/crc.cpp'
sources += 'src/pngchunk.cpp'
sources += 'src/png.cpp'
sources += 'src/encoder.cpp'
sources += 'src/decoder.cpp'

executable('fsteg', sources, dependencies: deps, include_directories: incdir, install: true)
