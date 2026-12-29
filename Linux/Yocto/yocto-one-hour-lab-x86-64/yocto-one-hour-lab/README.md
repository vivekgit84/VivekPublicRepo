# Yocto in One Hour: Build and Run Your First Custom Linux Image

A deliberately small, hands-on Yocto crash course. You will build a minimal Linux image
for QEMU, add one tiny C application through your own Yocto layer, rebuild, boot, and run it.

**Target:** QEMU x86-64 (`qemux86-64`)  
**Yocto branch used in these instructions:** `scarthgap` (Yocto Project 5.0 LTS)  
**Host assumed:** Ubuntu 22.04/24.04, with internet access and several GB of free disk space.

> First builds download and compile a lot of source code. The learning steps take about an hour,
> but the initial build may take longer depending on your machine and network.

---

## What you will build

```text
Ubuntu host
   |
   | BitBake executes metadata and tasks
   v
Poky + OpenEmbedded build system
   |
   +---- meta-hello layer
   |        |
   |        +---- hello_1.0.bb recipe
   |                 |
   |                 +---- hello.c
   |
   v
core-image-minimal + /usr/bin/hello
   |
   v
QEMU x86-64 virtual board
   |
   +---- Linux kernel
   +---- root filesystem
   +---- /usr/bin/hello  --> "Hello from my Yocto image!"
```

## 60-minute learning plan

| Time | Do this | Understand |
|---|---|---|
| 0–10 min | Prepare host and fetch Poky | What Yocto/Poky is |
| 10–20 min | Configure and build base image | Machine, image, BitBake |
| 20–35 min | Inspect this custom layer and recipe | Layer, recipe, source, tasks |
| 35–45 min | Add the app to the image and rebuild | Package installation |
| 45–60 min | Boot QEMU and run the app | Kernel + rootfs + target |

Build/download time is machine-dependent and may exceed the time boxes.

---

## Prerequisites: [Windows WSL2 prerequisites](../../yocto_windows_wsl2_prerequisites.pdf)

## 0. Prepare Windows and install WSL2

This lab uses Ubuntu as the Yocto build host. If you are using Windows, run Ubuntu
inside WSL2, then build and run the x86-64 QEMU target from the Ubuntu terminal.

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
5. In PowerShell, verify the WSL and distribution versions:

```powershell
wsl --status
wsl --list --verbose
```

Ubuntu should show `VERSION 2`. If it shows version 1, run:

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

Use the Ubuntu terminal for all remaining Linux and Yocto commands in this guide.

### 0.3 Keep the project in the Linux filesystem

Store the Yocto project under your Ubuntu home directory, for example:

```text
/home/<linux-user>/yocto-lab/
```

Avoid placing the build tree under `/mnt/c`; using the WSL2 Linux filesystem generally
provides better build performance. Aim for at least 50 GB free disk space; more is
helpful for downloads, build output, and shared-state cache.

## 1. Install host packages

On Ubuntu:

```bash
sudo apt update
sudo apt install -y \
  build-essential chrpath cpio debianutils diffstat file gawk gcc git \
  iputils-ping libacl1 liblz4-tool locales python3 python3-git \
  python3-jinja2 python3-pexpect python3-pip python3-subunit \
  socat texinfo unzip wget xz-utils zstd qemu-system-x86
```

Set a UTF-8 locale if your host does not already have one:

```bash
sudo locale-gen en_US.UTF-8
```

Yocto builds need substantial disk space. Aim for at least 50 GB free for this exercise.

## 2. Get Poky and initialize a build directory

Poky is the reference distribution containing BitBake, OpenEmbedded metadata, and the
reference configuration.

```bash
mkdir -p ~/yocto-lab
cd ~/yocto-lab
git clone -b scarthgap https://git.yoctoproject.org/poky
cd poky
source oe-init-build-env build
```

After `source`, your shell is inside `~/yocto-lab/poky/build`.

**What happened?**

- `poky/`: the reference Yocto distribution and build metadata.
- `bitbake`: the task executor that parses recipes and runs build tasks.
- `build/`: your build configuration and generated output.
- `oe-init-build-env`: sets environment variables and moves into the build directory.

## 3. Configure the virtual machine and build a baseline image

Open `conf/local.conf` in the build directory and ensure these settings are present:

```conf
MACHINE = "qemux86-64"
```

For this first build, use the smallest standard reference image:

```bash
bitbake core-image-minimal
```

**What are these names?**

- `MACHINE`: describes the target hardware. Here it selects a 64-bit x86 QEMU machine.
- `core-image-minimal`: an image recipe describing a small bootable Linux image.
- `bitbake`: reads metadata, creates a task dependency graph, then fetches, configures,
  compiles, packages, and assembles the image.

The output is normally under:

```text
tmp/deploy/images/qemux86-64/
```

## 4. Inspect the custom project layer

Return to the project directory in another terminal, or use the path below:

```text
~/yocto-lab/yocto-one-hour-lab/meta-hello/
```

Copy this project's `meta-hello` directory into `~/yocto-lab/` next to `poky/`:

```bash
cp -r /path/to/yocto-one-hour-lab/meta-hello ~/yocto-lab/
```

Replace `/path/to/yocto-one-hour-lab` with the directory where you extracted this project.

### Component map

| File/component | Purpose |
|---|---|
| `meta-hello/` | Your own metadata layer; keeps your changes separate from Poky |
| `conf/layer.conf` | Tells BitBake this directory is a layer and where to find recipes |
| `recipes-demo/hello/` | Recipe area for the demo application |
| `hello_1.0.bb` | Recipe: instructions and metadata for building/installing the app |
| `files/hello.c` | The application's source code |
| `do_compile()` | Recipe task that compiles the C program |
| `do_install()` | Recipe task that stages the program into the target filesystem |

A **layer** is a collection of metadata. A **recipe** tells BitBake how to fetch or find source,
build it, package it, and install it. The `.bb` file is not a shell script that you run directly;
BitBake parses it and schedules its tasks.

## 5. Add the layer and include the application

Return to the initialized build shell. If you opened a new terminal, initialize it again:

```bash
cd ~/yocto-lab/poky
source oe-init-build-env build
```

Add your layer:

```bash
bitbake-layers add-layer ~/yocto-lab/meta-hello
```

Add this line to `conf/local.conf`:

```conf
IMAGE_INSTALL:append = " hello"
```

The leading space inside the quotes is intentional: it appends the `hello` package to the
image's package list.

Build again:

```bash
bitbake core-image-minimal
```

BitBake should build the `hello` recipe and include its package in the image. It reuses
previous build results where possible; it does not normally rebuild everything from scratch.

## 6. Boot the image in QEMU

From the same initialized build shell:

```bash
runqemu qemux86-64 nographic
```

Wait for Linux to boot. At the login prompt, log in as `root` (the standard QEMU development
configuration generally permits this for the reference image). Then run:

```bash
hello
```

Expected output:

```text
Hello from my Yocto image!
```

To exit QEMU when using the nographic terminal, press `Ctrl+A`, then `X`.

If the login behavior differs in your environment, inspect the QEMU console output and
the Yocto `debug-tweaks` documentation rather than changing security settings blindly.

---

## 7. Understand the recipe

Open `meta-hello/recipes-demo/hello/hello_1.0.bb`:

```bitbake
SUMMARY = "A tiny hello-world application"
DESCRIPTION = "A minimal C application packaged by a custom Yocto layer"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://COPYING;md5=REPLACE_WITH_COPYING_MD5"

SRC_URI = "file://hello.c file://COPYING"
S = "${WORKDIR}"

do_compile() {
    ${CC} ${CFLAGS} ${LDFLAGS} ${WORKDIR}/hello.c -o hello
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 hello ${D}${bindir}/hello
}
```

The actual recipe in this project contains the correct checksum. This simplified view highlights
the important pieces:

- `SUMMARY` / `DESCRIPTION`: human-readable metadata.
- `LICENSE` / `LIC_FILES_CHKSUM`: license declaration and integrity check.
- `SRC_URI`: source files used by the recipe. `file://` refers to files in the recipe's `files/`
  directory (or other configured file search paths).
- `${WORKDIR}`: recipe-specific working directory.
- `${CC}`: the cross-compiler selected by the Yocto build environment.
- `${D}`: temporary destination/staging root used during installation.
- `${bindir}`: target's binary directory, normally `/usr/bin`.
- `do_compile`: compile task.
- `do_install`: stage files into the package's target filesystem layout.

**Important:** `do_install()` does not copy directly into your Ubuntu host's `/usr/bin`.
`${D}` is a staging directory inside the build tree.

## 8. The whole flow in one minute

1. You choose a target using `MACHINE`.
2. You choose the contents using an image recipe such as `core-image-minimal`.
3. Your layer contributes metadata without modifying Poky itself.
4. Your application recipe describes how to compile and install the program.
5. BitBake executes the required tasks and creates packages.
6. The image build includes the requested package.
7. QEMU boots the generated kernel and root filesystem.

## Troubleshooting

- **`bitbake: command not found`**: run `source oe-init-build-env build` from the Poky directory.
- **Layer not found**: check that `~/yocto-lab/meta-hello/conf/layer.conf` exists and rerun
  `bitbake-layers add-layer`.
- **Recipe not found**: check the recipe path is
  `meta-hello/recipes-demo/hello/hello_1.0.bb`.
- **Disk space errors**: free disk space; Yocto uses large download and build directories.
- **QEMU command not found**: install `qemu-system-x86` in Ubuntu and verify
  `qemu-system-x86_64 --version`.
- **QEMU does not start**: confirm the image build completed and inspect
  `tmp/deploy/images/qemux86-64/`; check the QEMU console output for the reported error.
- **Expecting a specific physical board**: `qemux86-64` is a generic x86-64 QEMU
  machine, not an emulator for a particular PC or embedded board. A different board
  requires a supported QEMU machine model and a compatible Yocto `MACHINE` configuration.

## After the one-hour lab

Try these small experiments, one at a time:

1. Change the application's printed message and rebuild.
2. Add a second source file to `SRC_URI` and compile it.
3. Add a configuration file under `/etc` using `do_install()`.
4. Run `bitbake -c listtasks hello` to inspect recipe tasks.
5. Run `bitbake -e hello` and search for `WORKDIR`, `CC`, and `SRC_URI`.

## Official references

- Yocto Project documentation: https://docs.yoctoproject.org/
- Yocto Quick Build: https://docs.yoctoproject.org/5.0/brief-yoctoprojectqs/
- Yocto Overview and Concepts: https://docs.yoctoproject.org/5.0/overview-manual/
- BitBake User Manual: https://docs.yoctoproject.org/5.0/bitbake-user-manual/
- Bootlin training materials: https://bootlin.com/docs/

Use documentation for the same Yocto release branch as your checkout. This lab uses `scarthgap`
(5.0 LTS); do not mix its instructions with a different branch without checking for changes.
