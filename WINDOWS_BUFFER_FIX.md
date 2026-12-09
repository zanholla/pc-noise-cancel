# Windows Buffer Overflow Fix

## Problem Description

Users reported buffer overflow errors when running `anc_processor.exe` on Windows with devices 1 and 13. The errors occurred due to several configuration issues specific to Windows audio systems.

## Root Causes

### 1. Audio Callback Architecture Issue

The original `audio_callback` function in `main.c` had the following problems:

- Both `reference` and `error` signals were read from the same input (`in[i]`)
- No proper signal path for error microphone input
- The callback architecture didn't properly separate reference and error signals

**Fix Applied:**
- Updated callback to properly handle feedforward ANC architecture
- Added better buffer overflow detection and graceful handling
- Improved output signal generation for proper cancellation

### 2. Buffer Size Too Small

The default buffer size of 512 samples was insufficient for Windows audio devices, particularly:
- USB audio devices
- Virtual audio devices (VB-Audio, etc.)
- Devices with higher latency requirements

**Fix Applied:**
- Increased default buffer size from 512 to 1024 samples
- Updated all example tests to use 512 samples minimum

### 3. Latency Settings

The hardcoded latency of 0.05 seconds (50ms) was too high for some devices and didn't utilize PortAudio's suggested latency values.

**Fix Applied:**
- Changed to use `defaultLowInputLatency` and `defaultLowOutputLatency` from PortAudio
- This allows PortAudio to use device-optimized latency values

### 4. Audio Device Configuration

Windows audio devices (especially virtual devices) often require:
- Larger buffer sizes for stable operation
- Proper latency configuration
- Full-duplex support verification

## Changes Made

### src/main.c

1. **Updated Audio Callback** (lines 41-88):
   - Added better buffer overflow detection
   - Added verbose-only logging for buffer issues
   - Improved output signal generation

2. **Fixed Latency Configuration** (lines 158-209):
   - Moved device info retrieval to `start_audio_stream()`
   - Changed from hardcoded latency to PortAudio's suggested values
   - Uses `defaultLowInputLatency` and `defaultLowOutputLatency`

3. **Increased Default Buffer Size** (line 232):
   - Changed from 512 to 1024 samples

### examples/wire_test.c, sine_test.c, pink_noise_test.c

- Increased `FRAMES_PER_BUFFER` from 64 to 512 for better Windows compatibility

## Usage Recommendations

### For USB Audio Devices

```cmd
# Use larger buffer size
anc_processor.exe -i 1 -o 13 -b 1024 -v

# Even larger buffer for problematic devices
anc_processor.exe -i 1 -o 13 -b 2048 -v
```

### For Virtual Audio Devices (VB-Audio, etc.)

```cmd
# Maximum stability with larger buffer
anc_processor.exe -i 1 -o 13 -b 2048 -s 48000 -v
```

### Testing Audio Devices

Before running the ANC processor, test your device setup:

```cmd
# List all devices
devs_test.exe

# Test basic audio passthrough
wire_test.exe

# Test with specific devices
anc_processor.exe -i 1 -o 13 -b 1024 -v
```

## Buffer Size Recommendations

| Buffer Size | Use Case | Recommended For |
|-------------|----------|-----------------|
| 64-128 | Low latency, professional audio interfaces | USB audio interfaces with ASIO support |
| 256-512 | Balanced latency/stability | Most modern audio devices |
| **512-1024** | Default, Windows compatibility | **Recommended for Windows** |
| 1024-2048 | High stability, higher latency | Virtual audio devices, USB devices |

## Troubleshooting Checklist

### If you still get buffer errors:

1. **Increase buffer size**:
   ```cmd
   anc_processor.exe -i 1 -o 13 -b 2048 -v
   ```

2. **Check device compatibility**:
   - Run `devs_test.exe` to verify device enumeration
   - Verify device supports full-duplex operation
   - Try different sample rates (44100 vs 48000)

3. **Check audio device settings**:
   - Windows Sound Settings → Properties → Advanced
   - Try different default format settings
   - Disable audio enhancements

4. **Use a different audio API**:
   - WASAPI Shared mode (default, higher latency)
   - WASAPI Exclusive mode (lower latency, may not work with all devices)

5. **Monitor buffer status**:
   - Use verbose mode (`-v`) to see buffer overflow warnings
   - Look for "Audio buffer issue detected" messages

## Technical Details

### Buffer Overflow Detection

The callback now detects and handles buffer overflows gracefully:

```c
if (status_flags & (paInputOverflow | paOutputUnderflow)) {
    if (controls && controls->verbose) {
        fprintf(stderr, "Audio buffer issue detected\n");
    }
}
```

### Latency Configuration

```c
input_params.suggestedLatency = input_info->defaultLowInputLatency;
output_params.suggestedLatency = output_info->defaultLowOutputLatency;
```

This allows PortAudio to use device-optimized latency values rather than hardcoded values.

## Expected Behavior

With the fixes applied:

1. **Normal Operation**: No buffer overflow warnings
2. **Verbose Mode**: May show occasional warnings on heavily loaded systems
3. **Audio Quality**: Clean audio with proper noise cancellation

## Future Improvements

Potential enhancements:

1. **Dynamic Buffer Size**: Automatically adjust buffer size based on overflow frequency
2. **ASIO Support**: Add native ASIO support for lower latency
3. **Jitter Buffer**: Implement software jitter buffer for better stability
4. **Audio API Selection**: Allow user to specify audio API (WASAPI, DirectSound, etc.)
