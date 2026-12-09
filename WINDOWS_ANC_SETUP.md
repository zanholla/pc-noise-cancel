# Windows ANC Setup - Final Solution

## Problem Solved

Users with separate microphone and speaker devices can now run ANC on Windows using **dual-stream audio**.

## How It Works

The solution uses **two separate PortAudio streams**:
1. **Input stream** - Captures ambient noise from the microphone (Device 1)
2. **Output stream** - Plays the cancellation signal to speakers (Device 13)
3. **Ring buffer** - Passes processed audio between streams with proper synchronization

## Usage

```cmd
# Basic usage with devices 1 (mic) and 13 (VoiceMeeter)
anc_processor.exe -i 1 -o 13 -b 1024 -s 44100 -v

# With larger buffer for stability
anc_processor.exe -i 1 -o 13 -b 2048 -s 44100 -v

# Using different sample rate
anc_processor.exe -i 1 -o 13 -b 1024 -s 48000 -v
```

## Command Line Options

| Option | Description |
|--------|-------------|
| `-i N` | Input device ID (microphone) |
| `-o N` | Output device ID (speakers/headphones) |
| `-s N` | Sample rate (44100 or 48000) |
| `-b N` | Buffer size (512-4096) |
| `-v` | Verbose mode (shows buffer status) |

## Testing

### List available devices
```cmd
devs_test.exe
```

### Test dual-stream with devices 1 and 13
```cmd
anc_processor.exe -i 1 -o 13 -b 1024 -s 44100 -v
```

Expected output:
```
Found 95 audio device(s)
Input device: Microphone (5- USB PnP Audio De (1 in, 0 out)
Output device: VoiceMeeter Input (VB-Audio Voi (0 in, 8 out)
Opening input stream on device 1...
Opening output stream on device 13...
Dual-stream audio created successfully
Opening input stream on device 1...
  Input channels: 1, Sample rate: 44100 Hz
Input stream opened successfully
Opening output stream on device 13...
  Output channels: 1, Sample rate: 44100 Hz
Output stream opened successfully
Input stream started
Output stream started
Audio streams started successfully
Starting ANC processing... Press Ctrl+C to stop
>
```

## Architecture

```
Ambient Noise
     ↓
[Microphone - Device 1] (Input Stream)
     ↓
[ANC Processor - Reference Signal]
     ↓
[Filter Controller - LMS Algorithm]
     ↓
[Ring Buffer]
     ↓
[Output Stream - Device 13]
     ↓
[Speakers - Cancelled Audio]
```

## Files Modified

| File | Description |
|------|-------------|
| `src/main.c` | Rewritten to use dual-stream audio |
| `src/dual_stream_audio.c` | New dual-stream implementation |
| `include/dual_stream_audio.h` | New header for dual-stream API |
| `src/CMakeLists.txt` | Added dual_stream_audio.c |
| `examples/dual_stream_test.c` | New test for dual-stream |

## Notes

1. **Sample rate matching**: Use `-s 44100` or `-s 48000` to match your devices
2. **Buffer size**: Increase to 2048 or 4096 if you see any audio issues
3. **Device IDs**: Use `devs_test.exe` to find your device IDs
4. **VoiceMeeter**: Device 13 works with VoiceMeeter routing

## Troubleshooting

### "Device unavailable" error
- Check if the device is in use by another application
- Try a different sample rate with `-s` option
- Check device capabilities with `devs_test.exe`

### No sound
- Verify the output device is correctly configured in Windows
- Check volume levels in Windows Sound Settings
- Try `-b 2048` to increase buffer size

### Buffer issues
- Increase buffer size: `-b 2048` or `-b 4096`
- Reduce sample rate: `-s 44100`
- Close other audio applications
