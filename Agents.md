# Active Noise Cancellation Project - Project Documentation

## Overview

This project implements **Active Noise Cancellation (ANC)** using standard microphone and headphones on both Linux and Windows platforms. The system measures and compensates for audio delay to properly match waveforms, with user-adjustable controls for waveform fine-tuning.

## Architecture Overview

```
┌─────────────────────────────────────────────────────────────┐
│                    Active Noise Cancellation                 │
├─────────────────────────────────────────────────────────────┤
│                                                               │
│  Reference Microphone → Preprocessing → Delay Estimation    │
│                              │                                │
│                              ├→ Adaptive Filter (LMS)         │
│                              │        ↓                        │
│  Playback Signal ────────────┴→ Add/Subtract ─→ Error Signal│
│                              │        ↓                        │
│                              ├→ Delay Adjustment              │
│                              │                                │
│  User Controls ←─────────────┴→ Waveform Modifier            │
│                                                               │
└─────────────────────────────────────────────────────────────┘
```

## Technical Components

### 1. Audio I/O Layer (PortAudio)
- **Cross-platform audio library** supporting Linux (ALSA/PulseAudio) and Windows (WASAPI/DirectSound)
- Handles full-duplex audio streaming (simultaneous capture and playback)
- Configurable buffer sizes for latency control

### 2. Delay Estimation
- **Cross-correlation algorithm** to measure time delay between reference microphone and playback
- Automatic delay tracking to adapt to environmental changes
- User-adjustable delay fine-tuning

### 3. Adaptive Filter (LMS Algorithm)
- **Least Mean Squares (LMS)** adaptive filter for noise cancellation
- Automatically adjusts filter coefficients to minimize error
- Tunable learning rate (step size)

### 4. Signal Processing Pipeline
- Preprocessing (pre-emphasis, normalization)
- Delay compensation
- Adaptive filtering
- Post-processing (de-emphasis, limiting)

## Implementation Guidance

### Prerequisites
- C compiler (GCC, Clang, MSVC)
- CMake 3.16+ for build system
- PortAudio library (cross-platform audio I/O)

### Build System
```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build
make -j$(nproc)

# Run
./anc_processor
```

### Key Implementation Notes

1. **Floating-point precision**: Use `float` or `double` for signal processing to maintain precision
2. **Buffer sizes**: Smaller buffers = lower latency but higher CPU usage
3. **Sample rate**: 44.1kHz or 48kHz are standard choices
4. **Mono vs Stereo**: Start with mono processing, extend to stereo if needed

## File Structure

```
pcnoisecancel/
├── CMakeLists.txt                    # Cross-platform build configuration
├── README.md                         # Project overview
├── Agents.md                         # This file
├── docs/                             # Documentation
│   ├── delay_measurement.md         # Delay estimation techniques
│   ├── lms_algorithm.md             # LMS filter implementation
│   └── testing.md                   # Testing procedures
├── src/
│   ├── main.c                       # Entry point
│   ├── audio/                       # Audio I/O layer
│   │   ├── audio_common.h          # Common audio definitions
│   │   ├── audio_linux.c           # Linux audio implementation
│   │   └── audio_windows.c         # Windows audio implementation
│   ├── delay/                       # Delay estimation
│   │   ├── cross_correlate.h       # Cross-correlation header
│   │   └── cross_correlate.c       # Cross-correlation implementation
│   ├── filter/                      # Adaptive filter
│   │   ├── lms_filter.h            # LMS filter header
│   │   └── lms_filter.c            # LMS filter implementation
│   └── control/                     # User controls
│       ├── controls.h              # Control interface
│       └── controls.c              # Control implementation
├── tests/                           # Unit and integration tests
│   ├── test_delay.c                # Delay estimation tests
│   ├── test_filter.c               # Filter tests
│   └── test_integration.c          # Full system tests
└── examples/                        # Example programs
    └── wire_test.c                 # Basic audio passthrough test
```

## Testing Strategy

### Hardware Requirements
- USB microphone (reference microphone)
- Headphones or speakers
- Audio interface with low latency

### Test Tools
1. **Soundcheck/REW** (Windows) - Room acoustics and frequency analysis
2. **KXStudio/Carla** (Linux) - Audio routing and analysis
3. **Audacity** - Audio recording and analysis
4. **SoX** (Sound eXchange) - Audio processing and analysis

### Test Procedures
1. **Audio Latency Measurement**
   - Measure system latency using loopback test
   - Verify delay estimation accuracy

2. **Noise Cancellation Effectiveness**
   - Record with and without cancellation
   - Analyze frequency response differences
   - Measure signal-to-noise ratio improvement

3. **Stability Testing**
   - Run extended tests (30+ minutes)
   - Monitor for audio dropouts
   - Verify filter convergence

## Git Workflow

### Commit Guidelines
1. **Small, focused commits** - Each commit should address one concern
2. **Descriptive messages** - Follow conventional commits format:
   - `feat: ` - New features
   - `fix: ` - Bug fixes
   - `docs: ` - Documentation changes
   - `test: ` - Test additions/changes
   - `refactor: ` - Code refactoring
   - `style: ` - Formatting changes
   - `perf: ` - Performance improvements

### Branch Strategy
```
main/          # Production-ready code (protected)
develop/       # Integration branch for features
feature/XXX    # Feature branches (delete after merge)
bugfix/XXX     # Bug fix branches (delete after merge)
```

### Push Policy
- Push feature branches to remote for backup
- Create PR/MR for code review before merging
- Ensure CI/CD passes before merging
- Tag releases with semantic versioning (v0.1.0)

## Technical References

### Active Noise Cancellation
- **Feedforward ANC**: Reference microphone → filter → cancellation
- **Feedback ANC**: Error microphone → filter → cancellation
- This project implements **feedforward ANC**

### Adaptive Filtering
- **LMS Algorithm**: Simple, robust, widely used
- **RLS Algorithm**: Faster convergence, higher complexity
- Start with LMS, consider RLS for future improvements

### Audio Processing
- **Nyquist theorem**: Sample rate must be > 2× highest frequency
- **Pre-emphasis**: Boost high frequencies before processing
- **De-emphasis**: Reverse pre-emphasis after processing

## Platform-Specific Considerations

### Linux
- Uses ALSA (Advanced Linux Sound Architecture)
- PulseAudio may be used for audio routing
- Real-time scheduling may be needed for low latency

### Windows
- Uses WASAPI (Windows Audio Session API)
- DirectSound as fallback
- Priority management for real-time audio

## Troubleshooting

### Common Issues
1. **Audio Dropouts**
   - Increase buffer size
   - Reduce sample rate
   - Check CPU usage

2. **Incorrect Delay Estimation**
   - Verify microphone placement
   - Check signal levels
   - Adjust cross-correlation window size

3. **Filter Instability**
   - Reduce learning rate
   - Check signal normalization
   - Verify delay parameters

## Future Enhancements
- Multi-channel support (stereo ANC)
- Frequency-domain processing (block LMS)
- Non-linear adaptive filters
- Machine learning-based cancellation
- Real-time parameter adjustment GUI

## License
This project is provided as-is for educational and research purposes.
