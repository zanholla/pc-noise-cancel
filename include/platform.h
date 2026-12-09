/* 
 * Platform abstraction header
 * Provides cross-platform definitions for common operations
 */

#ifndef PLATFORM_H
#define PLATFORM_H

/* Define all feature test macros before any includes */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 199309L
#endif

/* Common includes for all platforms */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Windows-specific definitions */
#ifdef _WIN32

/* Windows-specific includes */
#include <windows.h>
#include <direct.h>
#include <io.h>

/* Define POSIX-compatible functions for Windows */
#define R_OK    4
#define W_OK    2
#define X_OK    1
#define F_OK    0

/* Define sleep in seconds for Windows */
#define sleep(seconds) Sleep((seconds) * 1000)
#define usleep(microseconds) Sleep((microseconds) / 1000)

/* Define mkdir for Windows */
#define mkdir(path, mode) _mkdir(path)

/* Define file access for Windows */
#define access(path, mode) _access(path, mode)

/* Define snprintf for Windows (if not available) */
#if defined(_MSC_VER) && _MSC_VER < 1900
#define snprintf _snprintf
#endif

/* Define inline for older MSVC */
#if defined(_MSC_VER) && _MSC_VER < 1600
#define inline __inline
#define restrict __restrict
#endif

/* Get current time in seconds - Windows implementation */
static inline double get_time_seconds(void) {
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
}

/* Create directory if it doesn't exist - Windows implementation */
static inline int create_directory(const char *path) {
    if (_mkdir(path) == 0 || errno == EEXIST) {
        return 0;
    }
    return -1;
}

/* Get user home directory - Windows implementation */
static inline char *get_home_directory(void) {
    return getenv("APPDATA");
}

/* Platform-specific sleep in milliseconds - Windows implementation */
static inline void sleep_ms(int milliseconds) {
    Sleep(milliseconds);
}

#else

/* POSIX-specific includes (Linux, macOS, etc.) */
#include <unistd.h>
#include <sys/time.h>
#include <sys/select.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

/* Get current time in seconds - POSIX implementation */
static inline double get_time_seconds(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)tv.tv_sec + (double)tv.tv_usec / 1000000.0;
}

/* Create directory if it doesn't exist - POSIX implementation */
static inline int create_directory(const char *path) {
    struct stat st;
    if (stat(path, &st) == 0) {
        return 0;  /* Already exists */
    }
    return mkdir(path, 0755);
}

/* Get user home directory - POSIX implementation */
static inline char *get_home_directory(void) {
    return getenv("HOME");
}

/* Platform-specific sleep in milliseconds - POSIX implementation */
static inline void sleep_ms(int milliseconds) {
    /* Use select() for sub-second sleep as it's more portable than nanosleep */
    struct timeval tv;
    tv.tv_sec = milliseconds / 1000;
    tv.tv_usec = (milliseconds % 1000) * 1000;
    select(0, NULL, NULL, NULL, &tv);
}

#endif /* _WIN32 */

#endif /* PLATFORM_H */
