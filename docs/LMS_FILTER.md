# Documentation for LMS Adaptive Filter Implementation

## Overview

The LMS (Least Mean Squares) adaptive filter is the core algorithm for active noise cancellation. It automatically adjusts filter coefficients to minimize the error between the desired signal and the actual output.

## LMS Algorithm

### Basic Principle

The LMS algorithm updates filter coefficients iteratively to minimize the mean square error:

```
e[n] = d[n] - y[n]
w[n+1] = w[n] + μ * e[n] * x[n]
```

Where:
- `e[n]` = error at time n
- `d[n]` = desired signal (reference microphone)
- `y[n]` = filter output
- `w[n]` = filter coefficients
- `μ` = step size (learning rate)
- `x[n]` = input signal

### Filter Structure

```
x[n] → [z⁻¹] → [z⁻¹] → [z⁻¹] → ... → [z⁻¹] → sum → y[n]
          |       |       |           |
          w[0]    w[1]    w[2]        w[M-1]
```

## Implementation Details

### Filter Structure Definition

```c
typedef struct {
    size_t filter_length;     /* Number of taps */
    float *weights;           /* Filter coefficients */
    float *history;           /* Input history buffer */
    float step_size;          /* Learning rate */
    float power_estimate;     /* Signal power for normalization */
} LMSFilter;
```

### Core Algorithm

```c
float lms_filter_process(LMSFilter *filter, float input, float reference) {
    // Compute output: y[n] = Σ(w[k] * x[n-k])
    float output = 0.0f;
    for (size_t i = 0; i < filter->filter_length; i++) {
        output += filter->weights[i] * filter->history[i];
    }
    
    // Compute error: e[n] = input - output
    float error = input - output;
    
    // Update weights: w[k] = w[k] + μ * e * x[k]
    for (size_t i = 0; i < filter->filter_length; i++) {
        filter->weights[i] += filter->step_size * error * filter->history[i];
    }
    
    // Update history (shift samples)
    memmove(filter->history + 1, filter->history, 
            (filter->filter_length - 1) * sizeof(float));
    filter->history[0] = reference;
    
    return output;
}
```

## Step Size Selection

The step size μ controls convergence speed and stability.

### Selection Guidelines

| Scenario | Step Size | Notes |
|----------|-----------|-------|
| Slow convergence, stable | 0.0001 - 0.001 | Low noise environments |
| Medium convergence | 0.001 - 0.01 | General purpose |
| Fast convergence | 0.01 - 0.1 | High SNR, stable signals |
| Very fast | 0.1 - 0.5 | Risk of instability |

### Stability Condition

For convergence: `0 < μ < 2 / λ_max`

Where `λ_max` is the largest eigenvalue of the input correlation matrix.

### Adaptive Step Size

```c
// Calculate optimal step size based on signal power
float power = 0.0f;
for (size_t i = 0; i < filter_length; i++) {
    power += filter->history[i] * filter->history[i];
}
power /= filter_length;

// Normalize step size
float normalized_step = step_size / (power + 1e-10f);
```

## Performance Optimization

### 1. Circular Buffer Implementation

```c
// Efficient circular buffer for history
size_t history_pos = 0;

// Access sample at offset k from current position
float sample = history[(history_pos - k + filter_length) % filter_length];
```

### 2. SIMD Optimization (Optional)

For ARM NEON:
```c
// Process multiple coefficients at once
float32x4_t w_vec = vld1q_f32(weights);
float32x4_t x_vec = vld1q_f32(history);
float32x4_t prod = vmulq_f32(w_vec, x_vec);
// Accumulate...
```

### 3. Block Processing

Process multiple samples at once to reduce function call overhead:

```c
void lms_filter_process_block(
    LMSFilter *filter,
    const float *input,
    const float *reference,
    float *output,
    size_t frame_count
) {
    for (size_t i = 0; i < frame_count; i++) {
        output[i] = lms_filter_process(filter, input[i], reference[i]);
    }
}
```

## Convergence Analysis

### Training Curve

Typical MSE (Mean Squared Error) vs time:

```
MSE
│
│   ***********
│  **         ***
│ **             ***
│*                 *********
└────────────────────────────► Time
  Initial   Train    Converge
```

### Factors Affecting Convergence

1. **Input Signal Statistics**
   - White noise: Fast convergence
   - Correlated signals: Slower convergence

2. **Filter Length**
   - Longer filters: Better cancellation but slower convergence
   - Shorter filters: Faster but less effective

3. **Step Size**
   - Large: Fast but unstable
   - Small: Stable but slow

## Practical Implementation Notes

### Initialization

```c
// Create filter with appropriate parameters
LMSFilter *filter = lms_filter_create(128, 0.01f);

// Set initial delay compensation
filter_controller_set_delay(filter, expected_delay);

// Enable filter
filter_controller_set_enabled(filter, 1);
```

### Real-Time Operation

```c
// In audio callback
void audio_callback(const float *reference, const float *error, float *output, size_t count) {
    // Process each frame
    for (size_t i = 0; i < count; i++) {
        output[i] = lms_filter_process(filter, error[i], reference[i]);
    }
    
    // Periodically update delay estimate
    if (frame_count % UPDATE_INTERVAL == 0) {
        float new_delay = estimate_delay();
        filter_controller_set_delay(filter, new_delay);
    }
}
```

### Parameter Tuning

1. **Start with conservative values**
   - Filter length: 64-128 taps
   - Step size: 0.005-0.01
   - Update interval: 256-1024 frames

2. **Monitor convergence**
   - Track error power over time
   - Adjust step size if too slow/oscillating

3. **Fine-tune**
   - Increase filter length for better cancellation
   - Adjust step size for convergence speed

## Testing

### Unit Tests

1. **Convergence Test**: Verify filter adapts correctly
2. **Stability Test**: Ensure no divergence
3. **Reset Test**: Verify filter can be reset

### Integration Tests

1. **Noise Cancellation Test**: Measure SNR improvement
2. **Delay Tracking Test**: Verify adaptive delay adjustment
3. **Real-Time Test**: Ensure no audio dropouts

## Troubleshooting

### Filter Not Converging

**Symptoms:**
- Error doesn't decrease
- Output power doesn't change

**Solutions:**
- Increase step size
- Check signal connections
- Verify delay estimate is correct

### Filter Divergence

**Symptoms:**
- Error increases over time
- Output becomes distorted

**Solutions:**
- Decrease step size
- Add leak factor (leaky LMS)
- Normalize input signal

### Poor Cancellation

**Symptoms:**
- Some frequency bands not cancelled
- Inconsistent results

**Solutions:**
- Increase filter length
- Improve delay estimation
- Add preprocessing (bandpass filter)

## References

1. **Original Paper**: Widrow, B., and Stearns, S. D. (1985). "Adaptive Signal Processing"

2. **Textbooks**:
   - "Adaptive Filter Theory" by Simon Haykin
   - "Digital Signal Processing" by Proakis and Manolakis

3. **Online Resources**:
   - DSPRelated.com articles
   - MATLAB Adaptive Filtering examples

## File Reference

- **Header**: `src/filter/lms_filter.h`
- **Implementation**: `src/filter/lms_filter.c`
- **Controller**: `src/filter/filter_controller.c`
