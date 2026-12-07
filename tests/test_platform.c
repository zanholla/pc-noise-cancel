/* 
 * Platform-specific test utilities implementation
 */

#include "test_platform.h"

#ifdef _WIN32
#include <windows.h>
#include <stdlib.h>
#else
#include <time.h>
#include <sys/time.h>
#include <stdlib.h>
#endif

/* Get current time in milliseconds */
uint64_t test_get_time_ms(void) {
#ifdef _WIN32
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    
    /* Convert to milliseconds */
    ULARGE_INTEGER ui;
    ui.LowPart = ft.dwLowDateTime;
    ui.HighPart = ft.dwHighDateTime;
    
    /* Convert from 100ns intervals to milliseconds */
    return (uint64_t)(ui.QuadPart / 10000);
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
#endif
}

/* Get random float in range [-1, 1] */
float test_random_float(void) {
    return (float)(rand() / (double)RAND_MAX) * 2.0f - 1.0f;
}

/* Get random integer in range */
int test_random_int(int min, int max) {
    return min + rand() % (max - min + 1);
}