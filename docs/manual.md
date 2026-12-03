# Running without a service manager (s6, dinit, sysvinit, testing)

Use this if your init system isn't covered, or you just want to try the app
before installing a service.

## 1. Build and install without a service file

Install the build dependencies for your distro (see the other tutorials), then:

```bash
git clone https://github.com/betelqeyza/victus-control
cd victus-control
meson setup build --prefix=/usr -Dinit_system=none
ninja -C build
sudo ninja -C build install
```

## 2. Start the backend by hand

The backend must run as root because it writes to `/sys`:

```bash
sudo victus-backend
```

Leave it running and open the app from another terminal:

```bash
victus-control
```

Stop the backend with `Ctrl+C`.

## 3. Start it at boot with another init system

The backend runs in the foreground, writes logs to stdout/stderr, and exits
only when killed, so any supervisor can run it directly. Examples:

**s6 / s6-rc** (`/etc/s6/sv/victus-backend/run`, longrun):

```sh
#!/bin/execlineb -P
fdmove -c 2 1
/usr/bin/victus-backend
```

**dinit** (`/etc/dinit.d/victus-backend`):

```ini
type = process
command = /usr/bin/victus-backend
restart = true
logfile = /var/log/victus-backend.log
```

Then `sudo dinitctl enable victus-backend`.

**sysvinit / any `rc.local`** (no supervision, no restart on crash):

```sh
/usr/bin/victus-backend >/var/log/victus-backend.log 2>&1 &
```

## Uninstall

```bash
sudo ninja -C build uninstall
```
