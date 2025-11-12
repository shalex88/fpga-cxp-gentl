# FPGA CoaXPress GenTL Producer

Standard GenICam Transport Layer (GenTL) Producer for CoaXPress cameras connected via FPGA.

## Overview

This project implements a GenTL v1.6 compliant Producer library (.cti) that provides standardized access to CoaXPress cameras through FPGA memory-mapped I/O.

## Features

- **GenTL v1.6 Compliant**: Full implementation of EMVA GenICam Transport Layer specification
- **CoaXPress Support**: Hardware initialization and link configuration
- **Standard Interface**: Compatible with any GenICam-compliant application
- **FPGA Transport**: Memory-mapped access to FPGA registers at physical address 0x90000000
- **Single Stream**: Support for one data stream per device

## Architecture

```
GenTL Producer (libFpgaCXP.cti)
├── System Module      - Interface enumeration
├── Interface Module   - Device discovery
├── Device Module      - Device management + IPort
├── Stream Module      - Acquisition control
└── FpgaTransport      - CoaXPress hardware layer
```

## Building

### Prerequisites
- CMake 3.20+
- C++20 compiler
- GenICam reference implementation (optional, for IPort interface)
- Yocto SDK (for cross-compilation to embedded ARM)

### Native Build
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Cross-Compilation (Yocto)
```bash
source /path/to/sdk/environment-setup-*
mkdir build-arm && cd build-arm
cmake .. -DCMAKE_TOOLCHAIN_FILE=...
cmake --build .
```

## Usage

### With Standard GenTL Applications

The producer library (`libFpgaCXP.cti`) can be used with any GenICam-compliant application:

```cpp
#include "GenTLLoader.h"

// Load the producer
auto gentl = GenTLLoader::load("/path/to/libFpgaCXP.cti");

// Use standard GenTL API
gentl->GCInitLib();
TL_HANDLE tlh;
gentl->TLOpen(&tlh);
// ... enumerate interfaces, open devices, etc.
```

### Direct C API

```c
#include "GenTL.h"

GC_ERROR err;
TL_HANDLE tlh;
IF_HANDLE ifh;
DEV_HANDLE devh;

// Initialize library
err = GCInitLib();

// Open transport layer
err = TLOpen(&tlh);

// Enumerate interfaces
uint32_t numIf;
err = TLGetNumInterfaces(tlh, &numIf);

// Open first interface
char ifID[256];
size_t size = sizeof(ifID);
err = TLGetInterfaceID(tlh, 0, ifID, &size);
err = TLOpenInterface(tlh, ifID, &ifh);

// Enumerate and open device
err = IFUpdateDeviceList(ifh, nullptr, 0);
// ... open device, get port, access registers
```

## Hardware Requirements

- FPGA with CoaXPress interface at physical address 0x90000000
- Memory-mapped register access via /dev/mem
- CoaXPress camera connected to FPGA

## Configuration

Device path is passed during interface/device enumeration:
- Default: `/dev/mem@0x90000000`
- Configurable through TL/IF layer

## API Documentation

See [GenTL Specification v1.6](https://www.emva.org/standards-technology/genicam/) for complete API reference.

## License

[Specify your license here]

## Contact

[Your contact information]
