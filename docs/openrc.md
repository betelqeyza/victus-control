# Installing on OpenRC (Artix-openrc, Gentoo, Alpine)

## 1. Install build dependencies

Artix (OpenRC):

```bash
sudo pacman -S --needed git base-devel meson ninja gtk4
```

Gentoo:

```bash
sudo emerge --ask dev-vcs/git dev-build/meson dev-build/ninja gui-libs/gtk:4
```

Alpine:

```bash
sudo apk add git build-base meson ninja pkgconf gtk4.0-dev
```

## 2. Build and install

```bash
git clone https://github.com/betelqeyza/victus-control
cd victus-control
meson setup build --prefix=/usr -Dinit_system=openrc
ninja -C build
sudo ninja -C build install
```

This installs:

```
/usr/bin/victus-backend
/usr/bin/victus-control
/etc/init.d/victus-backend
```

## 3. Enable and start the service

```bash
sudo rc-update add victus-backend default
sudo rc-service victus-backend start
```

## 4. Check it is running

```bash
rc-service victus-backend status
# * status: started
```

## 5. Open the app

Launch **Victus Control** from your app menu, or run:

```bash
victus-control
```

## Managing the service

| Action | Command |
|---|---|
| Stop | `sudo rc-service victus-backend stop` |
| Start | `sudo rc-service victus-backend start` |
| Restart | `sudo rc-service victus-backend restart` |
| Disable at boot | `sudo rc-update del victus-backend default` |

## Logs

The backend's output is written to:

```bash
sudo tail -f /var/log/victus-backend.log
```

## Uninstall

```bash
sudo rc-service victus-backend stop
sudo rc-update del victus-backend default
sudo ninja -C build uninstall
```

## Troubleshooting

- **The service starts but the app can't connect**: check the log, then make sure
  `/tmp/victus_backend.sock` exists (`ls -l /tmp/victus_backend.sock`).
- **The app shows "Hwmon directory not found"**: the `hp_wmi` module isn't
  loaded or doesn't expose fans on your model. Check with `lsmod | grep hp_wmi`.
  On Alpine, make sure you're running the `linux-lts` or `linux-edge` kernel,
  not `linux-virt`.
- **Keyboard RGB doesn't work**: expected on everything except the 16-s1000
  (board 8C9C). See [README.md](README.md#hardware-support).
