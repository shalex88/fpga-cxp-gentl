# Project Structure

## Overview
Standalone GenTL v1.6 Producer library for CoaXPress cameras via FPGA.

## Directory Layout

```
fpga-cxp-gentl/
├── CMakeLists.txt          # Main project configuration
├── README.md               # Project documentation
├── STRUCTURE.md           # This file
├── .gitignore             # Git ignore rules
│
├── include/               # Public headers
│   └── GenTL.h           # GenTL v1.6 API (EMVA standard)
│
├── src/                   # Implementation
│   ├── CMakeLists.txt    # Library build configuration
│   ├── GenTL.cpp         # C API exports (extern "C")
│   ├── GenTLImpl.h       # Internal handle structures
│   ├── SystemModule.cpp  # Transport layer & interface enumeration
│   ├── DeviceModule.cpp  # Device management & IPort
│   ├── StreamModule.cpp  # Acquisition control
│   ├── FpgaTransport.h   # CoaXPress hardware interface
│   ├── FpgaTransport.cpp # FPGA memory-mapped I/O implementation
│   ├── GenTLLoader.h     # Dynamic loader utility
│   └── GenTLLoader.cpp   # dlopen/dlsym wrapper
│
├── examples/              # Example applications
│   ├── CMakeLists.txt
│   ├── simple_discovery.cpp   # Direct API usage
│   └── loader_example.cpp     # Dynamic loading demo
│
└── cmake/                 # CMake modules (for future use)
```

## Build Outputs

### Producer Library
- **libFpgaCXP.cti** - GenTL Producer shared library
  - Standard .cti extension (GenTL convention)
  - Can be loaded by any GenICam-compliant application
  - Exports all GenTL v1.6 C API functions

### Examples
- **simple_discovery** - Linked directly to producer
- **loader_example** - Demonstrates dynamic loading with GenTLLoader

## Key Components

### GenTL Modules
1. **System Module** (`SystemModule.cpp`)
   - TL layer initialization
   - Interface enumeration
   - Transport layer information

2. **Device Module** (`DeviceModule.cpp`)
   - Device discovery and opening
   - IPort implementation for register access
   - Device information queries

3. **Stream Module** (`StreamModule.cpp`)
   - Acquisition start/stop
   - Stream configuration
   - Buffer management (future)

### Hardware Layer
- **FpgaTransport** (`FpgaTransport.cpp/h`)
  - CoaXPress link initialization
  - Memory-mapped register access (0x90000000)
  - Implements GenICam IPort interface
  - Camera-agnostic transport

### Utilities
- **GenTLLoader** (`GenTLLoader.cpp/h`)
  - Runtime loading of .cti files
  - Function pointer resolution via dlsym
  - RAII cleanup with dlclose
  - Used for testing and integration

## Dependencies

### Required
- C++20 compiler
- CMake 3.20+
- Linux with /dev/mem access (for FPGA MMIO)

### Optional
- GenICam reference implementation (for IPort types)
- spdlog or similar (for logging)
- Yocto SDK (for cross-compilation)

## Integration

### As Producer Library
Applications load `libFpgaCXP.cti` at runtime:
```cpp
auto gentl = GenTLLoader::load("libFpgaCXP.cti");
gentl->GCInitLib();
// Use standard GenTL API...
```

### Direct Linking (Examples)
Examples link directly for simplicity:
```cpp
#include "GenTL.h"
GCInitLib();
TLOpen(&tlh);
// ...
```

## Version
- GenTL Standard: v1.6 (EMVA)
- Producer Version: 1.0.0
- Hardware: FPGA CoaXPress at 0x90000000
