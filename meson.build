project('kiroku', 'c',
  version: '0.1.0',
  default_options: ['warning_level=3'])

gtk4 = dependency('gtk4')

executable('kiroku',
  'src/main.c',
  dependencies: gtk4,
  install: true)