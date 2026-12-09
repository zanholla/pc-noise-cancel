# Windows Build Guide for PCNoiseCancel

This guide explains how to build PCNoiseCancel on Windows using CMake and Visual Studio.

## Prerequisites

1. **Visual Studio 2022** (Community Edition or higher) with C++ build tools
2. **CMake 3.16+** (download from https://cmake.org/)
3. **Git** (for cloning repositories)
4. **PortAudio library**

## Quick Start (Recommended: Using vcpkg)

### Step 1: Install vcpkg

```powershell
# Clone vcpkg repository
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

### Step 2: Install PortAudio

```powershell
# Install 64-bit version (recommended)
.\vcpkg install portaudio:x64-windows

# For 32-bit, use:
# .\vcpkg install portaudio:x86-windows
```

### Step 3: Build PCNoiseCancel

```powershell
# Navigate to your project directory
cd C:\path\to\pc-noise-cancel

# Create build directory
mkdir build
cd build

# Configure with CMake using vcpkg toolchain
# Replace C:\path\to\vcpkg with your actual vcpkg installation path
cmake -G "Visual Studio 17 2022" `
    -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake `
    -DPortAudio_DIR=C:/vcpkg/packages/portaudio_x64-windows ..

# Build
cmake --build . --config Release
```

### Step 4: Run

```powershell
# Run device enumeration test
.\Release\devs_test.exe

# Run the audio processor
.\Release\anc_processor.exe
```

## Alternative: Building PortAudio from Source

If you prefer to build PortAudio manually:

### Step 1: Clone and Build PortAudio

```powershell
# Clone PortAudio repository
git clone https://github.com/PortAudio/portaudio.git
cd portaudio

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX=C:/portaudio ..

# Build
cmake --build . --config Release

# Install to C:\portaudio
cmake --install . --config Release
```

### Step 2: Build PCNoiseCancel

```powershell
# Navigate to your project directory
cd C:\path\to\pc-noise-cancel

# Create build directory
mkdir build
cd build

# Configure with CMake
# Replace C:\path\to\portaudio with your actual PortAudio installation
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DPortAudio_LIBRARY=C:/path/to/portaudio/build/Release/portaudio.lib ^
    -DPortAudio_INCLUDE_DIR=C:/path/to/portaudio/include ..

# Build
cmake --build . --config Release
```

## Troubleshooting

### Error: "Ignoring extra path from command line"

**Cause**: Missing leading dash in CMake variable names. Using `DPortAudio_DIR=value` instead of `-DPortAudio_DIR=value`.

**Solution**: Always use `-DVariableName=value` syntax:
```powershell
# Wrong:
cmake -G "Visual Studio 17 2022" DPortAudio_DIR=C:/portaudio ..

# Correct:
cmake -G "Visual Studio 17 2022" -DPortAudio_DIR=C:/portaudio ..
```

### Error: "Cannot open include file: 'portaudio.h': No such file or directory"

**Cause**: PortAudio include directory not found by CMake.

**Solution**: Explicitly specify the PortAudio paths:
```powershell
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DPortAudio_LIBRARY=C:/portaudio/build/Release/portaudio.lib ^
    -DPortAudio_INCLUDE_DIR=C:/portaudio/include ..
```

### Error: "Cannot open include file: 'sys/time.h': No such file or directory"

**Cause**: The project includes platform-specific POSIX headers that don't exist on Windows.

**Solution**: This is fixed in the current version. The project now uses `include/platform.h` which provides cross-platform definitions.

### No Audio Devices Found

**Cause**: PortAudio may not detect audio devices correctly on some Windows configurations.

**Solution**: 
1. Ensure your audio drivers are up to date
2. Try running `devs_test.exe` to see what devices are detected
3. Use the `-i` and `-o` flags to specify devices explicitly

## Building from Command Prompt (cmd.exe)

If you prefer cmd.exe over PowerShell:

```cmd
cd C:\path\to\pc-noise-cancel
mkdir build
cd build

cmake -G "Visual Studio 17 2022" -A x64 ^
    -DPortAudio_LIBRARY=C:\portaudio\build\Release\portaudio.lib ^
    -DPortAudio_INCLUDE_DIR=C:\portaudio\include ^

cmake --build . --config Release
```

Note: Use `^` for line continuation in cmd.exe (not backtick `` ` `` like in PowerShell).

## Running the Application

### Command Line Options

```
ANC Processor - Active Noise Cancellation
Usage: anc_processor.exe [options]

Options:
  -h, --help        Show this help message
  -v, --verbose     Enable verbose output
  -q, --quiet       Disable status display
  -i, --input N     Use input device N
  -o, --output N    Use output device N
  -s, --samplerate  Sample rate (default: 44100)
  -b, --buffersize  Buffer size (default: 512)
```

### Buffer Size Recommendations

Windows audio devices (especially virtual devices like VB-Audio) often require larger buffer sizes for stable operation:

| Buffer Size | Use Case |
|-------------|----------|
| 64-256 | Low latency, Linux systems |
| **512** | Default (balanced) |
| **1024-2048** | High latency, Windows USB/VB-Audio |

**Example for VB-Audio devices:**
```powershell
.\Release\anc_processor.exe -i 1 -o 13 -b 1024 -v
```

### Example Usage

```powershell
# Run with default settings
.\Release\anc_processor.exe

# With larger buffer for Windows stability
.\Release\anc_processor.exe -b 1024

# Specify input and output devices with larger buffer
.\Release\anc_processor.exe -i 1 -o 13 -b 1024

# Use higher sample rate
.\Release\anc_processor.exe -s 48000

# Verbose output
.\Release\anc_processor.exe -v
```

### Console Commands

While the application is running, you can use these commands:

```
help         - Show this help
status       - Toggle status display
delay <val>  - Set delay in samples
step <val>   - Set LMS step size
enable       - Enable filter
disable      - Disable filter
quit/exit    - Quit application
```

## Testing Your Build

1. **Test device enumeration**:
   ```powershell
   .\Release\devs_test.exe
   ```

2. **Test audio passthrough**:
   ```powershell
   .\Release\wire_test.exe
   ```

3. **Run full ANC processor**:
   ```powershell
   .\Release\anc_processor.exe
   ```

## Notes

- Windows audio latency is typically higher than Linux due to different audio subsystems
- Consider using ASIO drivers for lower latency on Windows
- Some audio devices may not support full-duplex operation
- The application requires a working microphone and headphones/speakers
