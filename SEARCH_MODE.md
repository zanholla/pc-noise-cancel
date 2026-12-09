# ANC Processor - Dedicated Search Mode

## Overview

The search mode has been redesigned for proper interactive use. It runs in the background during audio processing, allowing you to hear the effect while the search iterates through delay values.

## How Search Works

### 1. Start Search
```cmd
search <center> <range> <step>
```
- **center**: Starting delay center (e.g., 50)
- **range**: Total range to search (e.g., 100 means search from center-50 to center+50)
- **step**: Increment per iteration (e.g., 0.5)

Example: `search 50 100 0.5` searches from -0 to +100 in 0.5 sample steps

### 2. Search Runs During Audio
- Search iterates through delay values automatically
- Audio plays continuously while search runs
- Error is measured and best delay is tracked
- Status shows `[RUNNING]` while searching

### 3. Stop Search
```cmd
searchdone
```
- Stops the search
- Shows best delay found and error
- Automatically applies best delay to fine tuning

## Usage Example

```cmd
anc_processor.exe -i 1 -o 13

# Set coarse delay
> delay 50

# Start search with center=50, range=100, step=0.5
> search 50 100 0.5
[SEARCH] Started: center=50.00, range=100.00, step=0.5000

# Search runs - you can hear changes
Status:
  Filter: ON      Step: 0.010000  Delay: 50.00    (+25.50 fine)
  Search:  Best delay = 28.00      (current: 25.50    ) [RUNNING]

# Stop search and apply best
> searchdone
[SEARCH] Stopped. Best delay: 28.00 samples (error: 0.123456)
[SEARCH] Applied best delay to fine tuning
```

## Search Algorithm

1. **Initialization**: Sets `delay_fine_tune` to `center - range/2`
2. **Iteration**: For each audio buffer:
   - Measures error (difference between signals)
   - Tracks best error found
   - Updates `delay_fine_tune` by `step` amount
   - Continues until `delay_fine_tune > center + range/2`
3. **Completion**: Best delay is stored and can be applied

## Features

- **Continuous audio**: Search runs during playback
- **Real-time feedback**: Status updates show current and best delay
- **Automatic application**: Best delay applied when search stops
- **Narrowing**: Use `searchdone` then `search` with smaller range around best delay

## Command Syntax

| Command | Description |
|---------|-------------|
| `search <center> <range> <step>` | Start search |
| `searchdone` | Stop search and apply best |

## Status Display

When search is running:
```
Status:
  Filter: ON      Step: 0.010000  Delay: 50.00    (+25.50 fine)
  Search:  Best delay = 28.00      (current: 25.50    ) [RUNNING]
```

## Tips

1. **Start with wide range**: `search 50 200 1.0`
2. **Narrow down**: When found, `search <best-5> 20 0.25`
3. **Fine tune**: `fine <value>` for sub-step adjustments

## Technical Details

- Search modifies `delay_fine_tune` in the filter controller
- Best error and corresponding delay are tracked in `SearchState`
- Search runs during audio processing (every buffer)
- Search can be stopped at any time with `searchdone`