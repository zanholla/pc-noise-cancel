/* 
 * Build instructions for Active Noise Cancellation project
 */

# Quick Start

## Prerequisites

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    pkg-config \
    portaudio19-dev \
    libasound2-dev
```

### Linux (Fedora/RHEL)
```bash
sudo dnf install -y \
    gcc gcc-c++ make cmake \
    portaudio-devel \
    alsa-lib-devel
```

### Windows
1. Install Visual Studio Build Tools or Visual Studio
2. Install CMake
3. Download and install PortAudio for Windows
4. Add PortAudio to system PATH

## Building

### Linux/macOS
```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j$(nproc)
```

### Windows
```powershell
mkdir build
cd build
cmake -G "Visual Studio 17 2022" ..
cmake --build . --config Release
```

## Running

### Device Enumeration
```bash
./build/examples/devs_test
```

### Audio Wire Test
```bash
./build/examples/wire_test
```

### Main Application
```bash
./build/src/anc_processor
```

## Testing

```bash
cd build
ctest -V
```

## Installation (Optional)

### Linux/macOS
```bash
sudo make install
```

### Windows
```powershell
cmake --install . --prefix "C:\Program Files\ANC Processor"
```

## Troubleshooting

### "PortAudio not found"
- Install portaudio-dev (Linux) or PortAudio library (Windows)
- Set CMAKE_PREFIX_PATH to PortAudio installation directory

### Audio device not found
- Check audio device connections
- Verify drivers installed
- Run devs_test to list available devices

### Audio dropouts
- Increase buffer size in src/main.c
- Reduce sample rate
- Check CPU usage

## CMake Options

```bash
# Debug build
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Enable tests
cmake -DENABLE_TESTS=ON ..

# Install prefix
cmake -DCMAKE_INSTALL_PREFIX=/usr/local ..

# Build shared libraries
cmake -DBUILD_SHARED_LIBS=ON ..
```

## Docker Build (Optional)

```bash
docker build -t anc-processor .
docker run -it --device /dev/snd anc-processor
```
