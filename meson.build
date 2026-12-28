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
xext_dep = dependency('xext', required: true)
xft_dep = dependency('xft', required: true)
deps = [x11_dep, xext_dep, xft_dep]

if host_machine.system() == 'linux'
  pulse_dep = dependency('libpulse', required: true)
  deps += [pulse_dep]
endif

xpm_dep = dependency('xpm', required: true)
deps += [xpm_dep]

inc_dir = include_directories(['include', 'pixmaps'])
src_files = files(
  'src/main.c',
  'src/app.c',
  'src/rect.c',
  'src/msgbox.c',
  'src/tooltip.c',
  'src/utils.c',
  'src/oss.c'
)

executable(
    'jemiks',
    src_files,
    include_directories: inc_dir,
    dependencies: deps,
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
