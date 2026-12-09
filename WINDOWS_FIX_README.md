# Windows Buffer Overflow Fix - README

## Problem

Users experienced buffer overflow errors when running `anc_processor.exe` on Windows with devices 1 (Microphone) and 13 (VoiceMeeter Input).

## Root Cause

The error occurred because:
1. Device 1 (Microphone): Has **0 output channels** - can only record
2. Device 13 (VoiceMeeter Input): Has **0 input channels** - can only play
3. PortAudio cannot create a full-duplex stream when devices don't support both operations

## Solution

Use **loopback devices** that can capture audio while playing:

### Quick Start

1. **Find loopback devices**:
   ```cmd
   loopback_test.exe
   ```

2. **Use a loopback device** (e.g., Device 60):
   ```cmd
   anc_processor.exe -i 60 -o 60 -b 1024 -s 48000 -v
   ```

### Available Loopback Devices (from loopback_test.exe)

| Device ID | Name | Sample Rate | Recommended |
|-----------|------|-------------|-------------|
| 58 | Speakers (Realtek(R) Audio) [Loopback] | 48000 Hz | ✅ Yes |
| 60 | VoiceMeeter Input [Loopback] | 48000 Hz | ✅ Yes |
| 61 | Speakers (VB-Audio Virtual Cable) [Loopback] | 48000 Hz | ✅ Yes |

## What Was Fixed

### 1. Better Error Messages (src/main.c)
Instead of silent buffer overflows, users now see:
```
Warning: Input device 1 cannot output, output device 13 cannot input
Note: This setup requires WASAPI loopback or a single full-duplex device.
Consider using:
  - A single headset/microphone combo device
  - WASAPI loopback devices (if available)
  - A different virtual audio cable configuration
```

### 2. Loopback Detection Tool (examples/loopback_test.c)
New tool to identify devices that support loopback recording.

### 3. Buffer Size Improvements
- Default buffer increased from 512 to 1024 samples
- All examples updated to use minimum 512 samples

### 4. Latency Settings
Changed from hardcoded 50ms to PortAudio's device-optimized values.

## Files Changed

| File | Changes |
|------|---------|
| `src/main.c` | Device compatibility check, buffer size increase, latency fix |
| `examples/wire_test.c` | Buffer size: 64 → 512 |
| `examples/sine_test.c` | Buffer size: 64 → 512 |
| `examples/pink_noise_test.c` | Buffer size: 64 → 512 |
| `examples/loopback_test.c` | **NEW** - Loopback device detector |
| `examples/CMakeLists.txt` | Added loopback_test target |

## Documentation

| File | Purpose |
|------|---------|
| `WINDOWS_AUDIO_SETUP.md` | Complete Windows audio setup guide |
| `WINDOWS_BUFFER_FIX.md` | Technical buffer overflow analysis |
| `FIX_SUMMARY.md` | Summary of all changes |

## Verification

Run `verify_fix.ps1` to verify all changes are applied:
```powershell
.\verify_fix.ps1
```

## Testing

### Test Original Devices (Should Show Warning)
```cmd
anc_processor.exe -v -i 1 -o 13 -b 2048
```

### Test Loopback Devices (Should Work)
```cmd
anc_processor.exe -v -i 60 -o 60 -b 1024 -s 48000
```

## Why Loopback Devices Work

Loopback devices (e.g., `[Loopback]` suffix) can:
1. Capture audio being played to a device
2. Play audio simultaneously
3. Use the same audio engine for both operations

This enables true full-duplex operation required for ANC.

## Still Having Issues?

1. Increase buffer size: `-b 2048` or `-b 4096`
2. Use a different loopback device
3. Check Windows Sound Settings → "What you hear" option
4. Try sample rate matching: `-s 48000`

## Next Steps

For production use with your specific setup:
1. Use `loopback_test.exe` to find the best loopback device
2. Test with `wire_test.exe` to verify audio passthrough
3. Run `anc_processor.exe` with the loopback device
