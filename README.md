recalbox
========
![](https://s3-eu-west-1.amazonaws.com/forums.recalbox.com/8d81e556-aefb-4729-ad2f-9d7386eff4cd.png)

Welcome to the main recalbox repository!

Recalbox is an open-source operating system built for emulation. It provides an accessible, user-friendly platform to run classic games on a wide range of hardware devices. Designed with ease of use and performance in mind, Recalbox is perfect for retro gaming enthusiasts and developers interested in exploring advanced emulation technology. Contributions from the community are always welcome to help improve and expand this dynamic project.

This repository contains the complete source code needed to build Recalbox for various boards. Organized as a monorepo, all related components are housed together. This structure allows coordinated changes across different parts of the system (such as Buildroot, EmulationStation, and Configgen) in a single merge request, with our pipeline testing every component before building the final image.

Recalbox is an open-source project. We hope that you will contribute and help us improve this OS. However, if you are working on a fork, by respect for our work, please do not integrate our work-in-progress branches other than master. Wait for an official merge into the master branch before pulling changes.

Please use [**Issues**](https://gitlab.com/recalbox/recalbox/-/issues) to report bugs or request new features.

NEW: We have integrated external projects into this repository, transforming Recalbox into a comprehensive monorepo. This means:
- You can make changes to every part of Recalbox (buildroot, frontend, configgen, etc.) in a single merge request.
- The build pipeline now tests every project before building, ensuring better quality and stability.
- Reference commits are no longer needed in `packages.mk`, streamlining our development process.

## Recalbox Projects

- **recalbox**: [recalbox](https://gitlab.com/recalbox/recalbox)  
  This is the core repository containing the source code to build the Recalbox operating system. It includes all essential components required for emulation and system management.

- **emulationstation**: [emulationstation](./projects/frontend/)  
  The frontend interface for Recalbox, EmulationStation provides an intuitive way to browse and launch games. It is designed to be both visually appealing and highly customizable, catering to a variety of gaming setups.

- **configgen**: [configgen](./projects/frontend/)  
  This tool automates the configuration of joysticks and controllers, making it easier for users to set up their input devices without manual intervention.

- **recalbox-hardware**: [recalbox-hardware](./projects/recalbox-hardware/)  
  This component manages hardware-specific configurations and drivers, ensuring that Recalbox runs smoothly on a wide range of devices and peripherals.

- **recalbox-rgb-dual**: [recalbox-rgb-dual](./projects/recalbox-rgb-dual/)  
  Supports dual display setups through Device Tree integration and custom kernel modules, enhancing the gaming experience on systems that support multiple screens.

- **wpaf**: [wpaf](./projects/wpaf/)  
  Responsible for fan management, this project ensures optimal system cooling by dynamically controlling the fan speed based on system temperature.

- **piboy**: [piboy](./projects/piboy/)  
  Detects and configures Piboy DMG hardware, enabling specialized support for this device to ensure all features work correctly.

## Useful links

- [www.recalbox.com](https://www.recalbox.com): The official Recalbox website, offering downloads, news, and community resources.
- [Recalbox Wiki](https://wiki.recalbox.com): A comprehensive resource with documentation, guides, and FAQs.
- [forum.recalbox.com](https://forum.recalbox.com): The Recalbox forum, where users can get support, share tips, and discuss new features.

# How to build (Linux only) ![Build status](https://gitlab.com/recalbox/recalbox/badges/master/pipeline.svg?style=flat-square)

Recalbox currently supports building on Linux. Follow the steps below to compile Recalbox for your preferred board.

### General steps

1. **Install Docker**  
   Visit [docs.docker.com/install/](https://docs.docker.com/install/) to install Docker for your system. After installation, make sure your user belongs to the `docker` group:
   ```bash
   sudo usermod -a -G docker $USER
   ```
   Log off and log back in for the changes to take effect.

2. **Clone the repository**  
   ```bash
   ARCH="rpi4" && git clone https://gitlab.com/recalbox/recalbox.git recalbox-${ARCH}
   ```
   Replace `rpi4` with your target architecture if needed.

3. **Build Recalbox**  
   ```bash
   export ARCH="rpi4"
   cd recalbox-${ARCH}
   ./scripts/linux/recaldocker.sh
   ```
   The build process depends on your CPU power. When it finishes, you will find the resulting Recalbox image in `output/images/recalbox/`.

### Customize build

You can set the following environment variables to customize the build:
- `ARCH`: Forces the target architecture (see available architectures in the [`configs`](configs) directory). If not set, the script attempts to infer the architecture from your directory name.
- `RECALBOX_VERSION`: Sets the build version number (for display purposes only).
- `PACKAGE`: Builds a single package instead of the entire system.

After building, you will see several directories in your `recalbox-${ARCH}` folder:
- `host`: Contains output compiled for your host machine.
- `dl`: Stores downloaded packages.
- `output`: Contains all compiled files (including your final Recalbox image).

### Custom command and menuconfig

You can pass custom commands through the build script. For example:
```bash
ARCH=rpi4 && ./scripts/linux/recaldocker.sh make menuconfig
```
This allows you to run `menuconfig` and modify system options before compiling. If you have never built Recalbox before, set up the default configuration for your board:
```bash
ARCH=rpi4 && ./scripts/linux/recaldocker.sh make "recalbox-${ARCH}_defconfig" && make menuconfig
```
Remember that your custom command overrides the default build command, so you may need to copy relevant variables from the script.

### Known issues

The Docker build process works only on Linux. If you encounter DNS-related errors such as:
```
W: Failed to fetch http://archive.ubuntu.com/ubuntu/dists/xenial/InRelease  Temporary failure resolving 'archive.ubuntu.com'
```
it typically means Docker cannot resolve DNS entries. If `/etc/resolv.conf` is empty (often when everything is managed by `network-manager`), Docker may not know which DNS to use. Fix it by adding a DNS server in `/etc/default/docker`:
```
DOCKER_OPTS="--dns IP.OF.YOUR.DNS"
```
Replace `IP.OF.YOUR.DNS` with your actual DNS server address. Then restart Docker:
```bash
sudo service docker restart
```
After that, try building again.
```bash
docker build -t "recalbox-dev" .
```