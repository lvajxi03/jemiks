project(
  'jemiks',
  'c',
  version: '0.0.1',
  default_options: [
    'warning_level=3',
    'c_std=c23'
  ]
)

x11_dep = dependency('x11', required: true)
pulse_dep = dependency('libpulse', required: true)
xpm_dep = dependency('xpm', required: true)

inc_dir = include_directories(['include', 'pixmaps'])
src_files = files(
  'src/main.c',
  'src/app.c',
  'src/rect.c',
  'src/msgbox.c'
)

executable(
    'jemiks',
    src_files,
    include_directories: inc_dir,
    dependencies: [x11_dep, pulse_dep, xpm_dep],
    install: true
)

# .desktop file
install_data(
  'data/jemiks.desktop',
  install_dir: get_option('datadir') / 'applications'
)

# .svg icon
install_data(
  'data/jemiks.svg',
  install_dir: get_option('datadir') / 'icons/hicolor/scalable/apps'
)
