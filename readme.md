# WOLU - Wake-on-LAN Utility

![GitHub branch check suites](https://img.shields.io/github/check-suites/Sora3e8/wolu/main?style=for-the-badge&label=CI&color=23181717) [![GitHub Release](https://img.shields.io/github/v/release/Sora3e8/wolu?sort=semver&display_name=release&style=for-the-badge&label=Release&color=23181717)](https://github.com/Sora3e8/wolu/releases/latest)

A minimal (C-style) c++11 Wake-on-LAN utility for Linux, Unix, and Android (Termux).  
Compatible with Wake-on-LAN which use magic packet.  

For reference see wikipedia: [Wake-on-LAN](https://en.wikipedia.org/wiki/Wake-on-LAN)

## Features

- Minimal C++11 implementation
- Simple command-line interface
- Cross-platform support (Linux, Unix, Android via Termux)  
- [ ] Password support (pending...)

## Usage

```
Usage: wolu <interface> <mac-address>
interface - Interface to send wake-on-lan signal through
mac-address - physical address of the machine you want to wake up
```

## Installation

### From Source

```bash
 git clone https://github.com/Sora3e8/wolu.git && cd wolu/build
 cmake -DCMAKE_BUILD_TYPE=Release .. && cmake --build .
 sudo cmake --build . --target install
```

## Uninstall 

> [!CAUTION]
> Do not uninstall this way, if you have installed this util through package manager.</br>
> Use your package manager instead!</br>


### From source

```bash
sudo rm $(which wolu)
```
