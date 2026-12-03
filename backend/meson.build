executable('victus-backend',
  sources: ['src/main.cpp'],
  install: true,
  install_dir: get_option('bindir'))

fs = import('fs')
init_system = get_option('init_system')

if init_system == 'auto'
  if fs.is_dir('/run/systemd/system')
    init_system = 'systemd'
  elif fs.exists('/usr/bin/runsvdir') or fs.exists('/sbin/runsvdir') or fs.is_dir('/etc/runit')
    init_system = 'runit'
  elif fs.exists('/sbin/openrc-run') or fs.exists('/usr/bin/openrc-run')
    init_system = 'openrc'
  else
    init_system = 'none'
  endif
endif

sysconfdir = get_option('prefix') / get_option('sysconfdir')

if init_system == 'systemd'
  install_data('init/victus-backend.service',
    install_dir: sysconfdir / 'systemd' / 'system')
elif init_system == 'runit'
  install_data('init/runit/run',
    install_dir: sysconfdir / 'sv' / 'victus-backend',
    install_mode: 'rwxr-xr-x')
  install_data('init/runit/log/run',
    install_dir: sysconfdir / 'sv' / 'victus-backend' / 'log',
    install_mode: 'rwxr-xr-x')
elif init_system == 'openrc'
  install_data('init/openrc/victus-backend',
    install_dir: sysconfdir / 'init.d',
    install_mode: 'rwxr-xr-x')
endif

message('victus-backend service files: ' + init_system)
