# Yocto systemd Hello application project

This example is designed for **Yocto Project Scarthgap (5.0 LTS)** and a
`qemuarm64` learning build. It adds a small C application to a Yocto image and
enables a systemd service so the application starts automatically at boot.

## Prerequisites: [Windows WSL2 prerequisites](../../yocto_windows_wsl2_prerequisites.pdf)

## 1. Project contents

```text
meta-hello/
├── conf/
│   └── layer.conf
└── recipes-demo/
    └── hello/
        ├── hello_1.0.bb
        └── files/
            ├── COPYING
            ├── hello.c
            └── hello.service
```

The application stays running and writes a message to the journal every
10 seconds. It handles SIGTERM so systemd can stop it cleanly.

## 2. Copy the layer into your Yocto workspace

Extract this ZIP inside Ubuntu/WSL2, then copy or move `meta-hello` into
`~/yocto/` so the path is:

```text
/home/<your-linux-user>/yocto/meta-hello
```

For example, if the ZIP is in your Windows Downloads folder and is accessible
from WSL at `/mnt/c/Users/<WindowsUser>/Downloads/`:

```bash
cd ~/yocto
unzip /mnt/c/Users/<WindowsUser>/Downloads/yocto-systemd-hello-project.zip
```

If extraction creates a nested project directory, move `meta-hello` from that
directory into `~/yocto/`. The final layer path should be `~/yocto/meta-hello`.

## 3. Add the layer

Start from your Poky directory:

```bash
cd ~/yocto/poky
source oe-init-build-env build
bitbake-layers add-layer ~/yocto/meta-hello
```

This adds the layer path to `build/conf/bblayers.conf`. It does not copy the
layer into Poky.

## 4. Configure systemd and include the package

Edit:

```text
~/yocto/poky/build/conf/local.conf
```

For a `qemuarm64` build, make sure this is set:

```bitbake
MACHINE = "qemuarm64"
```

Add these settings (do not add duplicate conflicting settings):

```bitbake
DISTRO_FEATURES:append = " systemd"
VIRTUAL-RUNTIME_init_manager = "systemd"
DISTRO_FEATURES_BACKFILL_CONSIDERED += "sysvinit"
VIRTUAL-RUNTIME_initscripts = ""

IMAGE_INSTALL:append = " hello"
```

If you already set `MACHINE`, keep your existing choice. The example above
assumes the ARM64 QEMU machine.

## 5. Build the image

```bash
bitbake core-image-minimal
```

The first build may take a long time. BitBake reuses completed tasks on later
builds. You do not need to clean the entire build directory just because you
changed the recipe or service file.

## 6. Boot the image

```bash
runqemu qemuarm64 nographic
```

Inside the QEMU guest, check:

```bash
systemctl status hello.service
systemctl is-enabled hello.service
journalctl -u hello.service
```

Expected enablement result:

```text
enabled
```

The service should be active and print a message approximately every 10 seconds.
You can follow its messages with:

```bash
journalctl -fu hello.service
```

Stop the service for a test:

```bash
systemctl stop hello.service
systemctl status hello.service
```

Start it again:

```bash
systemctl start hello.service
```

Exit QEMU's nographic console with **Ctrl+A**, then **X**.

## 7. What the recipe is doing

- `inherit systemd` uses Yocto's systemd integration class.
- `SYSTEMD_SERVICE:${PN}` tells the class which service unit belongs to the package.
- `SYSTEMD_AUTO_ENABLE:${PN} = "enable"` enables the service in the image.
- `do_compile()` uses Yocto's selected target compiler (`${CC}`).
- `do_install()` stages the executable under `/usr/bin` and the unit file under
  `${systemd_system_unitdir}`.
- `IMAGE_INSTALL:append = " hello"` puts the package into the root filesystem.

## 8. Important notes

- This is a learning example, not a production service template.
- It assumes the image uses systemd. If you use a distro configuration that
  does not support systemd, the service integration will not work as written.
- `qemuarm64` is a generic ARM64 QEMU machine, not Raspberry Pi hardware.
- The service intentionally remains in the foreground (`Type=simple`); do not
  background/fork the application when using this service type.
- If `systemctl` is unavailable in the guest, verify that systemd was selected
  and included by the image configuration.

## Official documentation

- Yocto Scarthgap systemd class:
  https://docs.yoctoproject.org/5.0/ref-manual/classes.html#systemd
- Yocto Scarthgap variable reference:
  https://docs.yoctoproject.org/5.0/ref-manual/variables.html
- systemd service unit documentation:
  https://www.freedesktop.org/software/systemd/man/latest/systemd.service.html
