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
cmake -G "Visual Studio 17 2022" -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake ..

# Build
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

# Configure with CMake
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
# Navigate to project
cd path\to\pcnoisecancel

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake -G "Visual Studio 17 2022" ^
    -DPortAudio_DIR=C:/portaudio ^
    -DCMAKE_PREFIX_PATH=C:/portaudio ..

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
cd path\to\pcnoisecancel\build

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

## Notes

- Windows audio latency is typically higher than Linux due to different audio subsystems
- Consider using ASIO drivers for lower latency on Windows
- Some audio devices may not support full-duplex operation
