/* 
 * CMake integration test helper
 * Used by CTest to run tests
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <test_name>\n", argv[0]);
        return 1;
    }
    
    const char *test_name = argv[1];
    int result = 0;
    
    printf("Running test: %s\n", test_name);
    
    if (strcmp(test_name, "delay") == 0) {
        result = system("cd /tmp && ./anc_processor_test_delay 2>&1");
    } else if (strcmp(test_name, "filter") == 0) {
        result = system("cd /tmp && ./anc_processor_test_filter 2>&1");
    } else if (strcmp(test_name, "integration") == 0) {
        result = system("cd /tmp && ./anc_processor_test_integration 2>&1");
    } else {
        fprintf(stderr, "Unknown test: %s\n", test_name);
        return 1;
    }
    
    return result;
}