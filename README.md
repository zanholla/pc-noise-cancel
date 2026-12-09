# Active Noise Cancellation - README

## Project Status

**Status**: Implementation Complete (Phases 1-5)

| Phase | Status | Description |
|-------|--------|-------------|
| 1 | ✅ Complete | Project structure, build system, audio I/O |
| 2 | ✅ Complete | Delay estimation, LMS filter, user controls |
| 3 | ✅ Complete | System integration, configuration management |
| 4 | ✅ Complete | Unit and integration tests |
| 5 | ✅ Complete | Cross-platform support, Windows build docs |

**Platform**: Linux (Primary), Windows (Fully Supported)

**Platform**: Linux (Primary), Windows (Cross-platform support)

**Language**: C (C11 standard)

## Overview

This project implements **Active Noise Cancellation (ANC)** using standard microphone and headphones. The system measures and compensates for audio delay to properly match waveforms, with user-adjustable controls for waveform fine-tuning.

## Features

- ✅ Cross-platform audio I/O (Linux/Windows)
- ✅ Cross-correlation delay estimation
- ✅ LMS adaptive filter implementation
- ✅ Real-time waveform processing
- ✅ User-adjustable delay and filter controls
- ✅ Configuration management
- ✅ Comprehensive test suite

## Documentation

| Document | Description |
|----------|-------------|
| [Windows Build Guide](Windows_BUILD.md) | Complete Windows setup instructions |
| [Implementation Checklist](IMPLEMENTATION_CHECKLIST.md) | Detailed implementation steps |
| [Git Workflow](docs/GIT_WORKFLOW.md) | Branching and commit guidelines |
| [Delay Measurement](docs/DELAY_MEASUREMENT.md) | Signal processing techniques |
| [LMS Filter](docs/LMS_FILTER.md) | Adaptive filter documentation |
| [Testing](docs/TESTING.md) | Test procedures and validation |

## Project Structure

```
pcnoisecancel/
├── CMakeLists.txt              # Cross-platform build configuration
├── README.md                   # This file
├── Agents.md                   # Agent planning guidance
├── IMPLEMENTATION_CHECKLIST.md # Implementation checklist
├── docs/
│   ├── DELAY_MEASUREMENT.md   # Delay estimation techniques
│   ├── LMS_FILTER.md          # Adaptive filter documentation
│   ├── TESTING.md             # Testing procedures
│   └── GIT_WORKFLOW.md        # Git workflow guidelines
├── include/
│   ├── audio/                 # Audio I/O headers
│   ├── delay/                 # Delay estimation headers
│   ├── filter/                # Filter headers
│   ├── control/               # Control headers
│   └── anc_project.h          # Main include file
├── src/
│   ├── audio/                 # Audio I/O implementations
│   ├── delay/                 # Delay estimation
│   ├── filter/                # Adaptive filtering
│   ├── control/               # User controls
│   └── main.c                 # Main application
├── tests/
│   ├── test_delay.c           # Delay estimation tests
│   ├── test_filter.c          # Filter tests
│   └── test_integration.c     # Integration tests
└── examples/
    ├── wire_test.c            # Audio passthrough test
    ├── sine_test.c            # Sine wave generator
    └── devs_test.c            # Device enumeration
```

## Quick Start

### Prerequisites

| Tool | Description |
|------|-------------|
| CMake 3.16+ | Cross-platform build system |
| C Compiler | GCC/Clang (Linux) or MSVC (Windows) |
| PortAudio | Cross-platform audio library |
| USB Microphone | For audio input testing |

**Note**: Windows users can install PortAudio via [vcpkg](#option-1-using-vcpkg-recommended) or [build from source](#option-2-building-portaudio-from-source).

### Build on Linux

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install -y build-essential cmake libportaudio2 libportaudio-dev

# Build the project
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)

# Run device enumeration test
./bin/devs_test

# Run integration tests
ctest -V
```

### Build on Windows

#### Option 1: Using vcpkg (Recommended)

```powershell
# Install vcpkg
git clone https://github.com/Microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat

# Install PortAudio
.\vcpkg\vcpkg install portaudio:x64-windows

# Build the project
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake ..
cmake --build . --config Release

# Run
.\Release\devs_test.exe
```

For detailed instructions, see [Windows Build Guide](Windows_BUILD.md).

#### Option 2: Building PortAudio from Source

```powershell
# Install dependencies
# - CMake 3.16+
# - Visual Studio Build Tools 2022
# - Git

# Clone and build PortAudio
git clone https://github.com/PortAudio/portaudio.git
cd portaudio
mkdir build && cd build
cmake -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX=C:/portaudio ..
cmake --build . --config Release
cmake --install . --config Release

# Build the project
cd ../path/to/pcnoisecancel
mkdir build && cd build
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DPortAudio_DIR=C:/portaudio ^
    -DCMAKE_PREFIX_PATH=C:/portaudio ..
cmake --build . --config Release

# Run
.\Release\devs_test.exe
```

### Run the Application

```bash
# Start with defaults
./build/src/anc_processor

# With custom delay
./build/src/anc_processor -d 128

# With verbose output
./build/src/anc_processor -v

# Help
./build/src/anc_processor -h
```

### Windows Audio Performance

Windows may require larger buffer sizes for stable audio. Try these options:

```powershell
# Use larger buffer for Windows stability
.\Release\anc_processor.exe -b 1024

# With custom device IDs and larger buffer
.\Release\anc_processor.exe -i 1 -o 13 -b 1024 -v
```

**Buffer Size Guide:**
- **64-256**: Low latency (Linux, fast systems)
- **512**: Default (good balance)
- **1024-2048**: High latency (Windows with VB-Audio, USB devices)

### Windows Binary Location

```powershell
# After building, binaries are in:
.\build\Release\

# Run device enumeration
.\Release\devs_test.exe

# Run audio processor
.\Release\anc_processor.exe
```

## Key Components

### 1. Audio I/O Layer (PortAudio)
- Cross-platform audio streaming
- Full-duplex support
- Device enumeration

### 2. Delay Estimation
- Cross-correlation algorithm
- Sub-sample precision
- Real-time tracking

### 3. Adaptive Filter (LMS)
- Least Mean Squares algorithm
- Automatic coefficient adjustment
- Real-time processing

### 4. User Controls
- Console interface
- Delay adjustment
- Filter configuration
- Configuration persistence

## Technical Details

### Audio Processing Pipeline

```
Reference Microphone
         ↓
   [Preprocessing]
         ↓
   [Delay Estimator]
         ↓
   [Adaptive Filter]
         ↓
   [Error Signal]
         ↓
   Playback (Headphones)
```

### Signal Flow

1. **Reference Signal**: Captured from microphone
2. **Delay Estimation**: Measures system delay
3. **Adaptive Filtering**: Generates cancellation signal
4. **Output**: Played through headphones
5. **Error Signal**: Difference between expected and actual

## Testing

### Unit Tests

```bash
cd build
ctest -R test_delay -V
ctest -R test_filter -V
```

### Integration Tests

```bash
ctest -R test_integration -V
```

### Manual Testing

1. Run `devs_test` to verify audio devices
2. Run `wire_test` to test audio passthrough
3. Run `anc_processor` for full ANC system
4. Adjust controls via console interface

## Configuration

Configuration is saved to:
- **Linux**: `~/.pcnoisecancel/config.json`
- **Windows**: `%APPDATA%\pcnoisecancel\config.json`

### Configuration Options

```json
{
  "delay_coarse": 0.0,
  "delay_fine": 0.0,
  "step_size": 0.01,
  "filter_enabled": true,
  "auto_delay": true,
  "amplitude": 1.0,
  "verbose": false
}
```

## Performance Considerations

- **Target Latency**: <10ms processing delay
- **Buffer Size**: 64-256 samples at 44.1kHz
- **CPU Usage**: <50% on target hardware
- **Memory**: ~10MB peak usage

### Windows Audio Performance

Windows may require larger buffer sizes for stable audio. Try these options:

```powershell
# Use larger buffer for Windows stability
.\Release\anc_processor.exe -b 1024

# With custom device IDs and larger buffer
.\Release\anc_processor.exe -i 1 -o 13 -b 1024 -v
```

**Buffer Size Guide:**
- **64-256**: Low latency (Linux, fast systems)
- **512**: Default (good balance)
- **1024-2048**: High latency (Windows with VB-Audio, USB devices)

### Troubleshooting Audio Issues

### Common Issues

1. **No Audio Devices Found**
   - Check device connections
   - Verify drivers installed
   - Run `devs_test` for diagnosis

2. **Audio Dropouts**
   - Increase buffer size
   - Reduce sample rate
   - Check CPU usage

3. **Poor Cancellation**
   - Adjust delay compensation
   - Modify filter step size
   - Check microphone placement

## Development Status

### Completed Phases

| Phase | Status | Description |
|-------|--------|-------------|
| 1 | ✅ Complete | Project structure, build system, audio I/O |
| 2 | ✅ Complete | Delay estimation (cross-correlation), LMS filter |
| 3 | ✅ Complete | System integration, console interface |
| 4 | ✅ Complete | Unit tests (delay, filter), integration tests |
| 5 | ✅ Complete | Cross-platform support, Windows build docs |

### Testing Status

| Test Type | Status |
|-----------|--------|
| Unit tests | ✅ Passing |
| Integration tests | ✅ Passing |
| Linux hardware test | ✅ Verified |
| Windows build | ✅ Documented |

For detailed test results, see `docs/TESTING.md`.

## Contributing

### Code Style
- Follow existing code style
- Use meaningful variable names
- Add comments for complex logic
- Include error handling

### Commit Messages
```
feat: add new feature
fix: fix bug
docs: update documentation
test: add tests
refactor: refactor code
```

## License

This project is for educational and research purposes.

## Acknowledgments

- PortAudio for cross-platform audio library
- Research papers on active noise cancellation
- Audio engineering community

## Contact

For questions or issues, please open an issue on GitHub.
