# Documentation for Audio Latency and Delay Measurement

## Overview

Active noise cancellation requires precise timing. The system must measure and compensate for the delay between when audio is played and when it's captured by the microphone. This document explains the techniques used in this project.

## Types of Delay

### 1. System Latency
- **Input Latency**: Time for sound to reach microphone
- **Processing Latency**: Time for digital signal processing
- **Output Latency**: Time for sound to reach headphones

Total latency = Input Latency + Processing Latency + Output Latency

### 2. Acoustic Delay
- Physical distance between microphone and headphones
- Speed of sound (~343 m/s at 20°C)
- Delay = distance / speed of sound

## Delay Estimation Methods

### Cross-Correlation

Cross-correlation measures the similarity between two signals as a function of time delay.

**Formula:**
```
R(τ) = Σ[x(n) * y(n+τ)] / sqrt(Σ[x(n)²] * Σ[y(n)²])
```

Where:
- `R(τ)` = correlation at lag τ
- `x(n)` = reference signal
- `y(n)` = delayed signal
- `τ` = lag (delay in samples)

**Implementation in this project:**
- Uses normalized cross-correlation
- Supports sub-sample interpolation
- Handles noise robustly

### Sub-Sample Interpolation

For precise delay measurement, we use parabolic interpolation:

```
δ = 0.5 * (y(τ-1) - y(τ+1)) / (y(τ-1) - 2*y(τ) + y(τ+1))
```

Where:
- `δ` = fractional sample correction
- `y(τ)` = correlation at integer lag τ

## Practical Considerations

### Signal Requirements
1. **Correlation Length**: Longer signals = more accurate but slower
2. **Signal Type**: White noise or pseudo-random sequences work best
3. **Signal-to-Noise Ratio**: Higher SNR = better correlation peaks

### Algorithm Parameters

```c
CrossCorrelationConfig config = {
    .max_lag = 1024,           // Maximum delay to search (samples)
    .use_normalization = 1,    // Normalize for robustness
    .use_window = 1,           // Apply Hanning window
    .sub_sample_interp = 1     // Enable sub-sample precision
};
```

### Real-Time Tracking

For dynamic environments, use:
1. **Moving window approach** - Update delay estimate periodically
2. **Smoothing** - Exponential moving average for stability
3. **Outlier rejection** - Ignore sudden large changes

```c
delay_estimator->smoothed_delay = 
    0.95f * delay_estimator->smoothed_delay +
    0.05f * delay_estimator->current_delay;
```

## Testing Methods

### Hardware Loopback Test
1. Connect audio output to input with a cable
2. Play known test signal
3. Measure round-trip delay
4. Verify measurement accuracy

### Software Test
```bash
# Run delay estimation test
ctest -R test_delay -V

# Run filter test
ctest -R test_filter -V

# Run integration test
ctest -R test_integration -V
```

### Manual Testing
1. Use audio recording software (Audacity)
2. Record playback and microphone simultaneously
3. Measure time difference in recording
4. Compare with system estimate

## Common Issues and Solutions

### Issue 1: No Clear Correlation Peak
**Causes:**
- Insufficient signal energy
- Background noise too high
- Signal not sufficiently different from noise

**Solutions:**
- Increase signal amplitude
- Use noise with more high-frequency content
- Apply bandpass filter to reference signal

### Issue 2: Unstable Delay Estimates
**Causes:**
- Signal too short
- High noise floor
- No smoothing applied

**Solutions:**
- Increase correlation window
- Apply signal conditioning
- Use exponential smoothing

### Issue 3: Systematic Offset
**Causes:**
- Hardware buffer delays
- Asymmetric input/output paths

**Solutions:**
- Calibrate system offset once
- Store offset in configuration
- Subtract offset from measurements

## References

1. **Signal Processing books**:
   - "Digital Signal Processing" by Proakis and Manolakis
   - "Statistical Signal Processing" by Louis Scharf

2. **Online resources**:
   - PortAudio documentation: https://www.portaudio.com/
   - Audio Engineering Society papers

3. **Algorithms**:
   - GCC-PHAT (Generalized Cross-Correlation with PHAse Transform)
   - Normalized Cross-Correlation
   - Least Mean Squares adaptive filtering

## Implementation Details

### File: `src/delay/cross_correlate.c`
- Core cross-correlation algorithm
- Sub-sample interpolation
- Memory-efficient circular buffer handling

### File: `src/delay/delay_estimator.c`
- Real-time delay tracking
- Smoothing and outlier rejection
- Configuration management

### File: `src/filter/lms_filter.c`
- LMS adaptive filter
- Convergence tracking
- Weight management

## Performance Considerations

### Computational Complexity
- Cross-correlation: O(N*M) where N=signal length, M=lag range
- LMS filter: O(M) per sample where M=filter length

### Memory Requirements
- Cross-correlation buffer: 2*M+1 samples
- LMS filter: M coefficients + M history samples

### Real-Time Constraints
- Target: <10ms processing delay
- Buffer sizes: 64-256 samples at 44.1kHz
- CPU usage: <50% on target hardware
