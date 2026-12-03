# Installing on systemd (Arch, Fedora, Debian/Ubuntu, ...)

## 1. Install build dependencies

Arch:

```bash
sudo pacman -S --needed git base-devel meson ninja gtk4
```

Fedora:

```bash
sudo dnf install git gcc-c++ meson ninja-build gtk4-devel
```

Debian/Ubuntu:

```bash
sudo apt-get install git g++ meson ninja-build libgtk-4-dev
```

## 2. Build and install

```bash
git clone https://github.com/betelqeyza/victus-control
cd victus-control
meson setup build --prefix=/usr -Dinit_system=systemd
ninja -C build
sudo ninja -C build install
```

This installs:

```
/usr/bin/victus-backend
/usr/bin/victus-control
/etc/systemd/system/victus-backend.service
```

## 3. Enable and start the service

```bash
sudo systemctl daemon-reload
sudo systemctl enable --now victus-backend.service
```

## 4. Check it is running

```bash
systemctl status victus-backend
```

## 5. Open the app

Launch **Victus Control** from your app menu, or run:

```bash
victus-control
```

## Managing the service

| Action | Command |
|---|---|
| Stop | `sudo systemctl stop victus-backend` |
| Start | `sudo systemctl start victus-backend` |
| Restart | `sudo systemctl restart victus-backend` |
| Disable at boot | `sudo systemctl disable victus-backend` |

## Logs

```bash
journalctl -u victus-backend -f
```

## Uninstall

```bash
sudo systemctl disable --now victus-backend
sudo ninja -C build uninstall
sudo systemctl daemon-reload
```

## Troubleshooting

- **The app shows "Hwmon directory not found"**: the `hp_wmi` module isn't
  loaded or doesn't expose fans on your model. Check with `lsmod | grep hp_wmi`.
- **Keyboard RGB doesn't work**: expected on everything except the 16-s1000
  (board 8C9C). See [README.md](README.md#hardware-support).
