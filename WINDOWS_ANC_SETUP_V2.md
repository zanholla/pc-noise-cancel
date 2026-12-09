# Windows ANC Setup - Final Version

## What's New

This version includes significant improvements:

### 1. **Dual-Stream Audio**
- Uses separate PortAudio streams for input and output
- Allows using different devices (mic + speakers) on Windows
- No more buffer overflow errors

### 2. **Improved Console Interface**
- **Beautiful header** with ASCII border
- **Clean command formatting**
- **Visual feedback** for all commands
- **Command history** (arrow keys for previous commands)

### 3. **Waveform Visualization**
- Real-time ASCII waveform display
- Shows signal amplitude
- Updates with status

### 4. **Fine Delay Tuning**
- `fine <value>` command for sub-sample precision
- Allows precise alignment of cancellation wave

### 5. **Looped Reference Mode**
- `loop <start> <end>` to isolate a section of audio
- Useful for steady-state noise cancellation
- `noloop` to disable

### 6. **Assisted Cancellation Search**
- `search <range> <step>` to start auto-search
- Automatically finds best cancellation point
- `searchdone` to stop and apply

## Usage

### Basic Start
```cmd
anc_processor.exe -i 1 -o 13 -b 1024
```

### With Verbose Output
```cmd
anc_processor.exe -i 1 -o 13 -b 1024 -v
```

### Console Commands

| Command | Description |
|---------|-------------|
| `help`, `?` | Show available commands |
| `clear` | Clear screen |
| `status` | Toggle waveform display |
| `quit`, `exit` | Quit application |
| `delay <val>` | Set coarse delay (samples) |
| `fine <val>` | Set fine delay (samples) |
| `step <val>` | Set LMS step size |
| `filter <on|off>` | Enable/disable filter |
| `loop <start> <end>` | Set loop range |
| `noloop` | Disable loop |
| `search <range> <step>` | Start search |
| `searchdone` | Stop search |

## Example Workflow

1. **Start the processor:**
   ```cmd
   anc_processor.exe -i 1 -o 13 -b 1024
   ```

2. **See status:**
   ```
   > status
   ```

3. **Fine-tune delay:**
   ```
   > fine 5.5
   ```

4. **Set loop range:**
   ```
   > loop 1000 5000
   ```

5. **Start search:**
   ```
   > search 200 0.5
   ```

6. **Stop search:**
   ```
   > searchdone
   ```

## Device Setup

For ambient noise cancellation:
- **Input**: Your microphone (Device 1)
- **Output**: Your speakers/headphones (Device 13 or similar)

## Files

| File | Description |
|------|-------------|
| `src/main.c` | Main application with console |
| `src/console.c` | New console implementation |
| `include/console.h` | Console API |
| `src/dual_stream_audio.c` | Dual-stream audio |
| `include/dual_stream_audio.h` | Dual-stream API |

## Testing

Run the console test to verify commands work:
```cmd
console_test.exe
```

Expected output shows all commands parsing correctly.
