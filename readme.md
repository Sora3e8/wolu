# WOLU - Wake-on-LAN Utility

A minimal (C-style) c++11 Wake-on-LAN utility for Linux, Unix, and Android (Termux).

## Features

- Minimal C++11 implementation
- Simple command-line interface
- Cross-platform support (Linux, Unix, Android via Termux)
- CMake build system
- Unit tests included

## Usage

```
Usage: wol <interface> <mac-address>
interface - Interface to send wake-on-lan signal through
mac-address - physical address of the machine you want to wake up
```

## Installation

### From Source

```bash
 git clone https://github.com/Sora3e8/wolu.git && cd wolu/build
 cmake -DCMAKE_BUILD_TYPE=Release .. && cmake --build .
 cmake -DCMAKE_BUILD_TYPE=Release .. && sudo cmake --build . --target install
```

## Uninstall 

> [!CAUTION]
> Do not uninstall this way, if you have installed this util through package manager.</br>
> Use your package manager instead!</br>


### From source

```bash
sudo rm $(which wol)
```
