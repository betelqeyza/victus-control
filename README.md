# victus-control

**victus-control** is a software for HP Victus 16-s1000 laptops with fan control and RGB keyboard settings.

**IMPORTANT:** You need to use [my fork](https://github.com/lustryrose882/betel-wmi-management) to make this work.

## Features

- **Fan Control**: Monitor and control the fan speeds (auto and max).
- **RGB Keyboard Settings**: Change keyboard backlighting colors, brightness and toggle on/off.
- **Service Support**: Backend runs as a systemd service.

## Requirements

- **Meson**: Required for building the project.
- **Ninja**: Used for the build process.
- **GTK4**: The frontend is developed using GTK4.
- **Systemd**: Backend runs as a systemd service.

## Installation

Step-by-step tutorials for each init system (systemd, runit/Void, OpenRC, manual) are in [docs/](docs/README.md).

### 1. Install Dependencies

Install the necessary dependencies:

For Arch-based systems:

```bash
sudo pacman -S meson ninja gtk4 systemd
```

For Debian/Ubuntu-based systems:

```bash
sudo apt-get install meson ninja-build libgtk-4-dev systemd
```

For Void Linux (runit, no systemd needed):

```bash
sudo xbps-install -S meson ninja gcc pkg-config gtk4-devel
```

### 2. Clone the Repository

```bash
git clone https://github.com/lustryrose882/victus-control
cd victus-control
```

### 3. Build 'n' install

```bash
meson setup build --prefix=/usr
ninja -C build
sudo ninja -C build install
```

The init system for the backend service is detected automatically. To choose it yourself, pass
`-Dinit_system=systemd|runit|openrc|none` to `meson setup`.

| init system | installed service file |
|---|---|
| systemd | `/etc/systemd/system/victus-backend.service` |
| runit (Void, Artix-runit) | `/etc/sv/victus-backend/` |
| OpenRC (Artix-openrc, Gentoo, Alpine) | `/etc/init.d/victus-backend` |
| none | nothing; start `/usr/bin/victus-backend` as root yourself |

### 4. Enable 'n' Start the Backend Service

```bash
sudo systemctl daemon-reload
sudo systemctl enable victus-backend.service
sudo systemctl start victus-backend.service
```

runit (Void Linux):

```bash
sudo ln -s /etc/sv/victus-backend /var/service/
sudo sv status victus-backend
```

The backend's logs go to syslog via `vlogger` (install and enable `socklog-void` to keep them).

OpenRC:

```bash
sudo rc-update add victus-backend default
sudo rc-service victus-backend start
```

### 5. Launch the Application

To launch the frontend application, search for "Victus Control" in your DE or run it directly from the terminal:

```bash
victus-control
```

## Usage
With victus-control, you can:

- Monitor and control fan speeds (MAX and AUTO only!!)
- Change keyboard backlighting colors and toggle on/off.

## Contributing
I swear this is my first time writing a GTK application, I need help to fix the current problems.

If you'd like to contribute to the project, please follow these steps:

Fork the repository, make your changes, submit a pull request.

Any contribution is welcome!!

## License
This project is licensed under the GPL3 License. See the LICENSE file for more details.