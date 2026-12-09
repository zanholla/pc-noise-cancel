# Windows Build Instructions for PCNoiseCancel

This guide provides instructions for building PCNoiseCancel on Windows using CMake.

## Prerequisites

- CMake 3.16 or later
- Visual Studio 2019 or 2022 with C++ build tools
- Git (for cloning repositories)

## Option 1: Using vcpkg (Recommended)

vcpkg is the easiest way to install PortAudio on Windows.

### Step 1: Install vcpkg

```powershell
# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
```

### Step 2: Install PortAudio

```powershell
# Install PortAudio for 64-bit Windows
.\vcpkg install portaudio:x64-windows

# For 32-bit Windows, use:
# .\vcpkg install portaudio:x86-windows
```

### Step 3: Build PCNoiseCancel

```powershell
# Navigate to your project directory
cd path\to\pcnoisecancel

# Create build directory
mkdir build
cd build

# Configure with CMake using vcpkg toolchain
# Important: Use -DVariableName=value syntax (not DVariableName=value)
# The error "Ignoring extra path" occurs when the leading dash is missing
cmake -G "Visual Studio 17 2022" `
    -DCMAKE_TOOLCHAIN_FILE=C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake `
    -DPortAudio_DIR=C:/vcpkg/packages/portaudio_x64-windows `
    -DCMAKE_PREFIX_PATH=C:/vcpkg/packages/portaudio_x64-windows ..

cmake --build . --config Release
```

### Step 4: Run

```powershell
# Run device enumeration test
.\Release\devs_test.exe

# Run audio processor
.\Release\anc_processor.exe
```

## Option 2: Building PortAudio from Source

If you prefer to build PortAudio manually:

### Step 1: Clone PortAudio

```powershell
git clone https://github.com/PortAudio/portaudio.git
cd portaudio
```

### Step 2: Build PortAudio

```powershell
# Create build directory
mkdir build
cd build

# Configure with CMake - use full path with proper -D syntax
cmake -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX=C:/portaudio ..

# Build
cmake --build . --config Release

# Install to C:\portaudio
cmake --install . --config Release
```

### Step 3: Set Environment Variables

```powershell
# Set PortAudio paths
$env:PORTAUDIO_ROOT = "C:\portaudio"
$env:PORTAUDIO_INCLUDE = "C:\portaudio\include"
$env:PORTAUDIO_LIB = "C:\portaudio\lib"
```

### Step 4: Build PCNoiseCancel

```powershell
# Navigate to your project directory
cd C:\path\to\pc-noise-cancel

# Create build directory
mkdir build
cd build

# Configure with CMake
# Replace C:\path\to\portaudio with your actual PortAudio installation

# Option A: Using find_package (if PortAudioConfig.cmake exists)
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DPortAudio_DIR=C:/path/to/portaudio ^
    -DCMAKE_PREFIX_PATH=C:/path/to/portaudio ..

# Option B: Explicit paths (if find_package doesn't work)
cmake -G "Visual Studio 17 2022" -A x64 ^
    -DPortAudio_LIBRARY=C:/path/to/portaudio/build/Release/portaudio.lib ^
    -DPortAudio_INCLUDE_DIR=C:/path/to/portaudio/include ..

# Build
cmake --build . --config Release
```

## Option 3: Using Pre-built Binaries

If you have a pre-built PortAudio library:

### Step 1: Locate Your PortAudio Installation

Find where PortAudio was installed. Typical locations:
- `C:\Program Files\PortAudio\`
- `C:\libs\portaudio\`

### Step 2: Configure CMake with Custom Paths

```powershell
cd C:\path\to\pc-noisecancel\build

# Replace C:\path\to\portaudio with your actual PortAudio installation
cmake -G "Visual Studio 17 2022" ^
    -DPortAudio_DIR="C:\path\to\portaudio" ^
    -DCMAKE_PREFIX_PATH="C:\path\to\portaudio" ..
```

## Troubleshooting

### CMake Cannot Find PortAudio

**Solution**: Use vcpkg or explicitly set PortAudio paths.

```powershell
cmake -G "Visual Studio 17 2022" ^
    -DPortAudio_DIR="C:\portaudio" ^
    -DCMAKE_PREFIX_PATH="C:\portaudio" ..
```

### Linker Errors with PortAudio

**Solution**: Ensure you're using the correct architecture (x64 vs x86).

For 64-bit build:
```powershell
cmake -G "Visual Studio 17 2022" -A x64 ..
```

For 32-bit build:
```powershell
cmake -G "Visual Studio 17 2022" -A Win32 ..
```

### Missing DLL Files at Runtime

PortAudio may depend on other DLLs (like OpenAL). Ensure these are in your PATH or in the same directory as your executable.

### Common CMake Errors

#### Error: "Ignoring extra path from command line"
**Cause**: Missing leading dash in CMake variable names. Using `DPortAudio_DIR=value` instead of `-DPortAudio_DIR=value`.

**Solution**: Always use `-DVariableName=value` syntax:
```powershell
# Wrong:
cmake -G "Visual Studio 17 2022" DPortAudio_DIR=C:/portaudio ..

# Correct:
cmake -G "Visual Studio 17 2022" -DPortAudio_DIR=C:/portaudio ..
```

#### Error: "Cannot open include file: 'portaudio.h': No such file or directory"
**Cause**: PortAudio include directory not found by CMake.

**Solution**: Explicitly specify the PortAudio paths (replace paths with your actual installation):
```powershell
cmake -G "Visual Studio 17 2022" ^
    -DPortAudio_DIR=C:/path/to/portaudio ^
    -DCMAKE_PREFIX_PATH=C:/path/to/portaudio ^
    -DPortAudio_INCLUDE_DIR=C:/path/to/portaudio/include ^
    -DPortAudio_LIBRARY=C:/path/to/portaudio/lib/portaudio.lib ..
```

## Testing on Windows

After building, test the installation:

1. **Device Enumeration**:
   ```powershell
   .\Release\devs_test.exe
   ```

2. **Audio Passthrough**:
   ```powershell
   .\Release\wire_test.exe
   ```

3. **Full ANC Application**:
   ```powershell
   .\Release\anc_processor.exe
   ```

## Debugging

### Enable Verbose Output
```powershell
.\Release\anc_processor.exe -v
```

### Check Audio Devices
```powershell
# List all input devices
.\Release\devs_test.exe --input

# List all output devices
.\Release\devs_test.exe --output
```

## Getting Help

If you encounter issues:

1. Check that PortAudio is correctly installed
2. Verify your build architecture matches (x64 vs x86)
3. Ensure audio drivers are up to date
4. Run `devs_test.exe` to verify device detection
5. Check the [troubleshooting section](#troubleshooting) above

## Additional Resources

- [../README.md](../README.md) - Project overview and quick start
- [../Windows_BUILD.md](../Windows_BUILD.md) - Detailed Windows setup guide
- [../docs/TESTING.md](../docs/TESTING.md) - Testing procedures
