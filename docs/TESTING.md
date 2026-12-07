# Testing Guide for Active Noise Cancellation Project

## Overview

This document describes the testing approach for the Active Noise Cancellation project, including unit tests, integration tests, and hardware validation.

## Test Structure

```
tests/
├── CMakeLists.txt              # Test build configuration
├── ctest_helper.c              # CTest integration helper
├── test_delay.c                # Delay estimation tests
├── test_filter.c               # LMS filter tests
└── test_integration.c          # Full system tests

examples/
├── wire_test.c                 # Audio passthrough test
├── sine_test.c                 # Sine wave generator
└── devs_test.c                 # Device enumeration
```

## Running Tests

### CMake Build System

```bash
# Configure with tests enabled
cmake -B build -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build build

# Run all tests
cd build && ctest -V

# Run specific test
ctest -R test_delay -V

# Run with coverage
ctest -T coverage
```

### Manual Test Execution

```bash
# Run delay estimation tests
./build/tests/test_delay

# Run filter tests
./build/tests/test_filter

# Run integration tests
./build/tests/test_integration

# Run device enumeration
./build/examples/devs_test

# Run sine wave test
./build/examples/sine_test

# Run wire test (audio passthrough)
# Build with: gcc -o wire_test examples/wire_test.c -lportaudio
./wire_test
```

## Test Categories

### 1. Unit Tests

#### Test: Basic Cross-Correlation (`test_basic_correlation`)
**Purpose**: Verify cross-correlation accuracy with known delay

**Test Setup**:
- Generate sine wave at 440 Hz
- Create delayed copy (100 samples)
- Add Gaussian noise (SNR ~10 dB)
- Compute cross-correlation

**Expected Results**:
- Delay estimate within 1 sample of actual
- Peak correlation > 0.8

**Pass Criteria**:
- `|estimated_delay - actual_delay| < 1.0 sample`

#### Test: Varying Delay (`test_varying_delay`)
**Purpose**: Test delay estimation across multiple delay values

**Test Cases**:
- 0 samples delay
- 50 samples delay
- 100 samples delay
- 200 samples delay
- 300 samples delay
- 400 samples delay

**Expected Results**:
- All delays estimated within 2 samples accuracy

#### Test: Sub-Sample Interpolation (`test_subsample_interpolation`)
**Purpose**: Verify sub-sample delay precision

**Test Cases**:
- 100.5 samples
- 200.25 samples
- 300.75 samples
- 400.125 samples

**Pass Criteria**:
- Error < 0.5 samples for all cases

### 2. Filter Tests

#### Test: Basic LMS Filter (`test_basic_filter`)
**Purpose**: Verify filter operates correctly

**Test Setup**:
- Input: Sine wave + noise
- Filter length: 64 taps
- Step size: 0.001
- Process 8192 samples

**Expected Results**:
- Output power < input power
- Filter converges

#### Test: Filter Convergence (`test_convergence`)
**Purpose**: Verify filter learns correct coefficients

**Test Setup**:
- Desired signal: 880 Hz sine wave
- Input: Desired + noise (SNR 0 dB)
- Step size: 0.005
- Filter length: 64

**Metrics**:
- Initial MSE vs final MSE
- Convergence rate

**Pass Criteria**:
- Final MSE < Initial MSE by >50%

#### Test: Filter Reset (`test_reset_filter`)
**Purpose**: Verify filter can be reset

**Test Setup**:
- Process first 512 samples
- Reset filter
- Process next 512 samples
- Verify no errors

### 3. Integration Tests

#### Test: Filter Controller (`test_filter_controller`)
**Purpose**: Verify controller interface

**Checks**:
- Controller creation
- Parameter setting/getting
- Enable/disable functionality

#### Test: Delay Estimator (`test_delay_estimator`)
**Purpose**: Verify delay tracking

**Checks**:
- Estimator creation
- Processing multiple frames
- Delay estimate retrieval

#### Test: Configuration (`test_config`)
**Purpose**: Verify config save/load

**Checks**:
- Save configuration to file
- Load configuration from file
- Verify values match

#### Test: Full Processing Chain (`test_full_chain`)
**Purpose**: Verify complete system operation

**Checks**:
- Create all components
- Process data through chain
- No memory leaks

## Hardware Validation Tests

### 1. Audio Passthrough Test

**Purpose**: Verify basic audio I/O works

**Procedure**:
1. Connect headphones to output
2. Connect microphone to input
3. Run `wire_test` application
4. Verify audio passes through

**Expected Results**:
- No distortion
- Acceptable latency (<50ms)
- No dropouts

### 2. Latency Measurement Test

**Tools Required**:
- Audio interface with loopback capability
- Measurement microphone
- Test equipment (oscilloscope or audio analyzer)

**Procedure**:
1. Play known test signal (e.g., impulse or sine sweep)
2. Record at both output and input
3. Measure time difference
4. Compare with system estimate

### 3. Noise Cancellation Effectiveness Test

**Purpose**: Measure noise cancellation performance

**Test Setup**:
```
[Noise Source] → [Microphone] → [ANC System] → [Headphones]
```

**Procedure**:
1. Generate continuous noise (e.g., 100 Hz sine wave)
2. Measure noise level at microphone
3. Activate ANC
4. Measure noise level at headphones
5. Calculate cancellation in dB

**Expected Results**:
- 10-20 dB cancellation at target frequency
- Flat frequency response

### 4. Real-World Testing

**Test Environments**:
1. Quiet room (background noise ~30 dB)
2. Moderate noise (office ~50 dB)
3. High noise (traffic ~70 dB)

**Metrics**:
- Signal-to-noise ratio improvement
- User comfort assessment
- Processing stability

## Test Results Documentation

### Test Report Template

```
Test Report: [Test Name]
Date: [YYYY-MM-DD]
Environment: [OS, Hardware]

Test Setup:
- [Describe test setup]

Results:
- Expected: [Expected result]
- Actual: [Actual result]
- Status: PASS/FAIL

Notes:
- [Any additional notes]
```

### Continuous Integration

Add to CI/CD pipeline:
```yaml
# .github/workflows/tests.yml
name: Tests

on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v3
      - name: Install dependencies
        run: sudo apt-get install portaudio19-dev cmake
      - name: Build
        run: cmake -B build && cmake --build build
      - name: Run tests
        run: cd build && ctest -V
```

## Debugging Test Failures

### Common Issues

#### Issue 1: Cross-Correlation Peak Not Found
**Symptoms**: Delay estimate is 0 or max_lag

**Debug Steps**:
1. Check signal energy (use `audio_calc_power`)
2. Verify signals are properly aligned
3. Check normalization

#### Issue 2: Filter Not Converging
**Symptoms**: Output power doesn't decrease

**Debug Steps**:
1. Verify step size is appropriate
2. Check signal levels (should be normalized)
3. Verify delay estimate is reasonable

#### Issue 3: Audio Dropouts
**Symptoms**: Audio cutting in/out

**Debug Steps**:
1. Check CPU usage
2. Verify buffer sizes are adequate
3. Check for race conditions

## Performance Testing

### Metrics to Track
- Processing latency
- CPU usage
- Memory usage
- Filter convergence time
- Cancellation effectiveness

### Benchmark Commands
```bash
# Profile application
valgrind --tool=callgrind ./build/src/anc_processor

# Monitor CPU
top -p $(pgrep anc_processor)

# Memory usage
valgrind --leak-check=full ./build/src/anc_processor
```

## References

- [PortAudio Testing Guide](https://www.portaudio.com/docs/)
- [CMake Testing Documentation](https://cmake.org/cmake/help/latest/manual/ctest.1.html)
- Audio Engineering Society standards for audio testing
