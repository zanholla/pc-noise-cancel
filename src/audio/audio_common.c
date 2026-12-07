/* 
 * Audio common implementation
 * Cross-platform audio I/O layer for Active Noise Cancellation
 */

#include "audio_common.h"
#ifdef _WIN32
#include "audio_windows.h"
#else
#include "audio_linux.h"
#endif

/* This file contains platform-independent audio functions that don't require
   platform-specific implementations. Platform-specific functions are in
   audio_linux.c and audio_windows.c */

/* Platform-specific function declarations */
#ifdef _WIN32
/* Windows implementations are in audio_windows.c */
#else
/* Linux implementations are in audio_linux.c */
#endif
