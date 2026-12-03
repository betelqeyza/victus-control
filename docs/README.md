# Installation tutorials by init system

victus-control has two parts:

- **`victus-backend`**: a small daemon that runs as root and reads/writes the
  `hp-wmi` sysfs files (fans, keyboard). It must be started by your init system.
- **`victus-control`**: the GTK4 app you open as a normal user. It talks to the
  backend through the socket `/tmp/victus_backend.sock`.

Pick the tutorial for your init system:

| Init system | Typical distros | Tutorial |
|---|---|---|
| runit | Void Linux, Artix (runit) | [runit.md](runit.md) |
| OpenRC | Artix (OpenRC), Gentoo, Alpine | [openrc.md](openrc.md) |
| systemd | Arch, Fedora, Debian/Ubuntu, most others | [systemd.md](systemd.md) |
| none / other | s6, dinit, sysvinit, or manual testing | [manual.md](manual.md) |

Not sure which one you have? Run:

```bash
ps -p 1 -o comm=
```

`runit` → runit, `systemd` → systemd, `init` with `/sbin/openrc` present → OpenRC.

## Hardware support

| Model | Board ID | Fans (AUTO/MAX + RPM) | Keyboard RGB |
|---|---|---|---|
| Victus 16-s1000 | 8C9C | yes (needs [betel-wmi-management](https://github.com/lustryrose882/betel-wmi-management)) | yes (same driver) |
| Victus 16-d0xxx | 88FA | yes, with the **stock** kernel `hp_wmi` driver | no |

Check your board ID with:

```bash
cat /sys/class/dmi/id/board_name
```

Check that the fan files exist (if this lists `fan1_input` and `pwm1_enable`,
fan control will work):

```bash
ls /sys/devices/platform/hp-wmi/hwmon/hwmon*/
```

> Only install the custom `betel-wmi-management` driver on board **8C9C**. It
> writes directly to embedded-controller registers that are specific to that board.
