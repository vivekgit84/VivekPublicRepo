# Yocto in One Hour: Build and Run Your First ARM64 Linux Image

A small hands-on Yocto Scarthgap learning project. Build a minimal ARM64 Linux image
for QEMU, add a tiny C application through a custom Yocto layer, rebuild, boot, and run it.

**Target:** QEMU ARM64 (`qemuarm64`)
**Yocto branch:** `scarthgap` (Yocto Project 5.0 LTS)
**Host:** Ubuntu 24.04 on WSL2

The first build can take considerably longer than one hour because Yocto downloads and
compiles many components.

## What you will build

```text
Windows host
  |
  +-- WSL2 / Ubuntu 24.04 (x86_64 build host)
        |
        +-- Poky + BitBake
        |     |
        |     +-- meta-hello layer
        |           |
        |           +-- hello_1.0.bb
        |                 |
        |                 +-- hello.c
        |
        +-- core-image-minimal
              |
              +-- ARM64 Linux kernel
              +-- ARM64 root filesystem
              +-- /usr/bin/hello
                    |
                    v
              QEMU ARM64 (qemuarm64)
```

> `qemuarm64` is a generic ARM64 QEMU machine, not a Raspberry Pi 3 or Raspberry Pi 4
> hardware emulator. It is suitable for learning cross-compilation, kernel booting,
> root filesystems, and application integration.

## prerequisites: ./yocto-one-hour-lab-arm64/yocto-one-hour-lab/yocto_windows_wsl2_prerequisites.pdf

## 0. Prepare Windows and install WSL2

This project builds the Linux image inside Ubuntu running under WSL2. QEMU will then
run the generated ARM64 image from that Ubuntu environment.

### 0.1 Install WSL2 and Ubuntu 24.04

On Windows 10 (supported recent versions) or Windows 11:

1. Open **PowerShell as Administrator**.
2. Install WSL and Ubuntu 24.04:

```powershell
wsl --install -d Ubuntu-24.04
```

3. Restart Windows if prompted.
4. Launch **Ubuntu 24.04 LTS** from the Start menu. On first launch, create your
   Linux username and password.
5. In PowerShell, verify that Ubuntu is using WSL version 2:

```powershell
wsl --status
wsl --list --verbose
```

The Ubuntu distribution should show `VERSION 2`. If it shows version 1, run:

```powershell
wsl --set-version Ubuntu-24.04 2
wsl --set-default-version 2
```

If WSL is already installed, update it with:

```powershell
wsl --update
```

### 0.2 Update Ubuntu

Open the Ubuntu terminal and run:

```bash
sudo apt update
sudo apt upgrade -y
```

Use the Ubuntu terminal for the remaining Linux and Yocto commands in this guide.

## 1. Host dependencies

In Ubuntu 24.04:

```bash
sudo apt update
sudo apt install -y \
  build-essential chrpath cpio debianutils diffstat file gawk gcc git \
  iputils-ping libacl1 liblz4-tool locales python3 python3-git \
  python3-jinja2 python3-pexpect python3-pip python3-subunit \
  socat texinfo unzip wget xz-utils zstd \
  qemu-system-arm qemu-utils
```

Make sure a UTF-8 locale is generated:

```bash
sudo locale-gen en_US.UTF-8
sudo update-locale LANG=en_US.UTF-8
```

If you just changed the locale, close and reopen Ubuntu, then check:

```bash
locale
```

Keep the project and Yocto build under the Linux filesystem (for example, `/home/vivek/yocto`),
not under `/mnt/c`. Aim for at least 50 GB free; 100 GB is more comfortable.

## 2. Get Poky and initialize the build

If you already cloned Poky and initialized the build, skip this section.

```bash
mkdir -p ~/yocto
cd ~/yocto
git clone -b scarthgap https://git.yoctoproject.org/poky
cd poky
source oe-init-build-env build
```

Whenever you open a new Ubuntu terminal, initialize the environment again:

```bash
cd ~/yocto/poky
source oe-init-build-env build
```

The `source` command sets up the BitBake environment in the current shell and changes
the current directory to `build/`.

## 3. Configure the ARM64 target

From the initialized build directory, edit:

```bash
nano conf/local.conf
```

Set the active machine assignment to:

```bitbake
MACHINE = "qemuarm64"
```

Make sure there is not another active `MACHINE` assignment overriding it.

Check:

```bash
grep -n '^[[:space:]]*MACHINE' conf/local.conf
```

## 4. Build the baseline ARM64 image

```bash
bitbake core-image-minimal
```

This is a cross-build: the build host is x86_64 Ubuntu, while the target is AArch64.
The build output is normally under:

```text
tmp/deploy/images/qemuarm64/
```

The first build can take a long time. BitBake reuses downloaded sources and cached
build results on later builds where possible.

## 5. Boot the ARM64 image

From the same initialized build shell:

```bash
runqemu qemuarm64 nographic
```

After Linux boots, log in as `root` if prompted and run:

```bash
uname -m
```

Expected architecture:

```text
aarch64
```

To exit QEMU in nographic mode, press `Ctrl+A`, then `X`.

## 6. Add the custom Hello World layer

Extract this project ZIP. It contains the `meta-hello` directory.

Copy the layer next to `poky`:

```bash
cp -r /path/to/yocto-one-hour-lab/meta-hello ~/yocto/
```

Replace `/path/to/yocto-one-hour-lab` with the actual extracted project directory.
If the directory already exists at `~/yocto/meta-hello`, do not copy it again.

Initialize the build environment if needed:

```bash
cd ~/yocto/poky
source oe-init-build-env build
```

Add the layer:

```bash
bitbake-layers add-layer ~/yocto/meta-hello
```

Check that BitBake sees it:

```bash
bitbake-layers show-layers
```

## 7. Add the application to the image

Edit `conf/local.conf` in the build directory:

```bash
nano conf/local.conf
```

Add:

```bitbake
IMAGE_INSTALL:append = " hello"
```

The leading space inside the quotes is intentional.

## 8. Rebuild the image with the application

```bash
bitbake core-image-minimal
```

The recipe is architecture-independent at source level. Yocto supplies the ARM64 cross-compiler
through `${CC}`, so the resulting executable is built for the ARM64 target.

## 9. Boot and test the application

```bash
runqemu qemuarm64 nographic
```

Inside the guest:

```bash
uname -m
hello
```

Expected output:

```text
aarch64
Hello from my Yocto image!
```

## 10. Understand the recipe

The recipe is located at:

```text
meta-hello/recipes-demo/hello/hello_1.0.bb
```

Important elements:

- `SRC_URI`: source files used by the recipe.
- `${CC}`: Yocto-selected cross-compiler.
- `${CFLAGS}` and `${LDFLAGS}`: compiler and linker flags.
- `do_compile()`: builds the application.
- `do_install()`: stages the executable under `${D}${bindir}`.
- `${D}`: temporary package staging root, not the Ubuntu host's `/usr`.

The application source is:

```text
meta-hello/recipes-demo/hello/files/hello.c
```

The source code and recipe do not need ARM-specific changes for this simple Hello World program.

## Troubleshooting

- **`bitbake: command not found`:** from `~/yocto/poky`, run `source oe-init-build-env build`.
- **Locale error:** generate `en_US.UTF-8`, reopen Ubuntu, and initialize the build environment again.
- **Wrong target:** check `MACHINE = "qemuarm64"` in `build/conf/local.conf`.
- **Layer not found:** check `~/yocto/meta-hello/conf/layer.conf`, then run `bitbake-layers add-layer ~/yocto/meta-hello`.
- **QEMU command not found:** install `qemu-system-arm qemu-utils` in Ubuntu, then verify `qemu-system-aarch64 --version`.
- **Trying to emulate a physical board (for example, a Raspberry Pi):** `qemuarm64` is not that board's model. Select a Yocto machine and QEMU machine model that are actually supported for the board; board peripherals, firmware, and boot flow may not all be emulated.
- **QEMU boot failure:** check that the build completed and inspect `tmp/deploy/images/qemuarm64/`.

## Official references

- Yocto Scarthgap 5.0 documentation: https://docs.yoctoproject.org/5.0/
- Yocto Quick Build: https://docs.yoctoproject.org/5.0/brief-yoctoprojectqs/
- BitBake User Manual: https://docs.yoctoproject.org/5.0/bitbake-user-manual/
- Poky source: https://git.yoctoproject.org/poky/
