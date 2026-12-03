# Installing on runit (Void Linux, Artix-runit)

## 1. Install build dependencies

Void Linux:

```bash
sudo xbps-install -S git meson ninja gcc pkg-config gtk4-devel
```

Artix (runit):

```bash
sudo pacman -S --needed git base-devel meson ninja gtk4
```

## 2. Build and install

```bash
git clone https://github.com/betelqeyza/victus-control
cd victus-control
meson setup build --prefix=/usr -Dinit_system=runit
ninja -C build
sudo ninja -C build install
```

`-Dinit_system=runit` is optional on a runit system (it is auto-detected), but
being explicit avoids surprises. This installs:

```
/usr/bin/victus-backend
/usr/bin/victus-control
/etc/sv/victus-backend/run
/etc/sv/victus-backend/log/run
```

## 3. Enable and start the service

runit starts a service as soon as it is linked into the active service directory.

Void Linux:

```bash
sudo ln -s /etc/sv/victus-backend /var/service/
```

Artix (runit):

```bash
sudo ln -s /etc/sv/victus-backend /run/runit/service/
```

## 4. Check it is running

```bash
sudo sv status victus-backend
# run: victus-backend: (pid 1234) 5s; run: log: (pid 1233) 5s
```

## 5. Open the app

Launch **Victus Control** from your app menu, or run:

```bash
victus-control
```

## Managing the service

| Action | Command |
|---|---|
| Stop | `sudo sv down victus-backend` |
| Start | `sudo sv up victus-backend` |
| Restart | `sudo sv restart victus-backend` |
| Disable at boot (Void) | `sudo rm /var/service/victus-backend` |
| Disable at boot (Artix) | `sudo rm /run/runit/service/victus-backend` |
| Disable without unlinking | `sudo touch /etc/sv/victus-backend/down` |

## Logs

The `log/run` script sends output to syslog through `vlogger`, which ships with
Void's `runit-void` package. To actually keep the logs on Void, enable socklog:

```bash
sudo xbps-install -S socklog-void
sudo ln -s /etc/sv/socklog-unix /var/service/
sudo ln -s /etc/sv/nanoklogd /var/service/
# then read them (as root, or add yourself to the socklog group):
sudo svlogtail daemon
```

If `vlogger` is not installed (e.g. on Artix), the log script discards the
output. To see the output directly, stop the service and run the backend by
hand: `sudo sv down victus-backend && sudo victus-backend`.

## Uninstall

```bash
sudo rm /var/service/victus-backend        # Void
# sudo rm /run/runit/service/victus-backend  # Artix
sudo ninja -C build uninstall
sudo rm -rf /etc/sv/victus-backend
```

## Troubleshooting

- **`sv: warning: victus-backend: unable to open supervise/ok`**: runit hasn't
  picked the service up yet. Wait ~5 seconds after linking it and retry.
- **The app shows "Hwmon directory not found"**: the `hp_wmi` module isn't
  loaded or doesn't expose fans on your model. Check with `lsmod | grep hp_wmi`
  and `ls /sys/devices/platform/hp-wmi/hwmon/`.
- **Keyboard RGB doesn't work**: expected on everything except the 16-s1000
  (board 8C9C). See [README.md](README.md#hardware-support).
