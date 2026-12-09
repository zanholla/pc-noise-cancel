# Windows Audio Setup for ANC - Complete Guide

## Problem Analysis

Your original error occurred because:
- **Device 1**: Microphone (1 in, 0 out) - Can only INPUT
- **Device 13**: VoiceMeeter Input (0 in, 8 out) - Can only OUTPUT

These two devices **cannot** be used together for full-duplex audio because:
1. Neither device supports both input and output
2. PortAudio cannot synchronize two different audio devices for true full-duplex

## Solution: Use WASAPI Loopback Devices

### Available Loopback Devices

From the loopback test, these devices can capture audio being played:

| Device ID | Name | Input Channels | Latency | Recommended |
|-----------|------|----------------|---------|-------------|
| 58 | Speakers (Realtek(R) Audio) [Loopback] | 2 | 3ms | YES |
| 60 | VoiceMeeter Input (VB-Audio) [Loopback] | 2 | 3ms | YES |
| 61 | Speakers (VB-Audio Virtual Cable) [Loopback] | 2 | 3ms | YES |
| 59 | Speakers (Steam Streaming Mic) [Loopback] | 2 | 3ms | |
| 62 | 3 - GF320B (AMD HD Audio) [Loopback] | 2 | 3ms | |

## Recommended Setup

### Option 1: Direct Loopback (Simplest)

Use a single loopback device that captures what's playing to your speakers:

```cmd
# Use loopback device to capture audio you're playing
anc_processor.exe -i 60 -o 60 -b 1024 -v

# Or with your specific setup:
anc_processor.exe -i 58 -o 58 -b 1024 -v
```

### Option 2: VoiceMeeter Setup

If using VoiceMeeter for routing:

1. In VoiceMeeter, configure the input device
2. Route audio to VoiceMeeter Input (Device 13)
3. Use **VoiceMeeter Input [Loopback]** (Device 60) as input for ANC

```cmd
# ANC with VoiceMeeter loopback
anc_processor.exe -i 60 -o 13 -b 1024 -v

# With verbose output to see buffer status
anc_processor.exe -i 60 -o 13 -b 2048 -v
```

### Option 3: Realtek Loopback (Hardware)

If you have Realtek HD Audio with Stereo Mix or loopback capability:

```cmd
anc_processor.exe -i 58 -o 14 -b 1024 -v
```

## Step-by-Step Testing

### Step 1: Test Loopback Detection
```cmd
.\loopback_test.exe
```

### Step 2: Test Audio Passthrough
```cmd
# Test with a loopback device
.\wire_test.exe
```

### Step 3: Run ANC with Loopback
```cmd
# Start with default loopback device
anc_processor.exe -i 60 -o 60 -b 1024 -v
```

### Step 4: Adjust Parameters
If you see buffer issues:
```cmd
# Increase buffer size
anc_processor.exe -i 60 -o 60 -b 2048 -v

# Try different sample rate
anc_processor.exe -i 60 -o 60 -b 2048 -s 48000 -v
```

## Windows Sound Settings Configuration

1. **Open Sound Settings**: `Win + I` → System → Sound
2. **Input Device**: Select your microphone (Device 1)
3. **Output Device**: Select your speakers/headphones
4. **Recording Tab**: Right-click → Show Disabled Devices
   - Enable "Stereo Mix" if available
   - Set as default if using loopback

## Troubleshooting

### Still getting buffer errors?

1. **Increase buffer size**:
   ```cmd
   anc_processor.exe -i 60 -o 60 -b 4096 -v
   ```

2. **Use a different loopback device**:
   ```cmd
   # Try different devices from loopback_test output
   anc_processor.exe -i 58 -o 58 -b 2048 -v
   ```

3. **Close other audio applications** that might conflict

4. **Check sample rate compatibility**:
   - Make sure all devices use the same sample rate (44100 or 48000)

### ANC not canceling noise?

1. **Verify microphone placement** - should be near noise source
2. **Check phase** - ANC inverts the signal; ensure speakers are wired correctly
3. **Adjust step size** for faster convergence:
   ```cmd
   # In ANC processor console:
   step 0.05
   ```

## Understanding the Architecture

```
Feedforward ANC with Loopback:

  Ambient Noise
       ↓
  [Microphone] → Reference Signal
       ↓
  [ANC Processor] → Inverted Signal
       ↓
  [Speakers] → Cancellation
       ↑
  [Loopback] → Captures what's played
```

The loopback device captures the audio being sent to speakers, which is used as the reference for the adaptive filter.
