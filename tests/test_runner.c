/* 
 * Test runner for all tests
 */

#include <stdio.h>
#include <stdlib.h>

extern int test_delay_main(void);
extern int test_filter_main(void);
extern int test_integration_main(void);

int main(int argc, char *argv[]) {
    int total_passed = 0;
    int total_failed = 0;
    int total_tests = 0;
    
    printf("========================================\n");
    printf("  Active Noise Cancellation Tests\n");
    printf("========================================\n\n");
    
    /* Run delay tests */
    printf("Running delay tests...\n");
    int delay_result = test_delay_main();
    total_tests++;
    if (delay_result == 0) {
        total_passed++;
        printf("  PASSED\n");
    } else {
        total_failed++;
        printf("  FAILED (code %d)\n", delay_result);
    }
    
    /* Run filter tests */
    printf("Running filter tests...\n");
    int filter_result = test_filter_main();
    total_tests++;
    if (filter_result == 0) {
        total_passed++;
        printf("  PASSED\n");
    } else {
        total_failed++;
        printf("  FAILED (code %d)\n", filter_result);
    }
    
    /* Run integration tests */
    printf("Running integration tests...\n");
    int integration_result = test_integration_main();
    total_tests++;
    if (integration_result == 0) {
        total_passed++;
        printf("  PASSED\n");
    } else {
        total_failed++;
        printf("  FAILED (code %d)\n", integration_result);
    }
    
    /* Summary */
    printf("\n========================================\n");
    printf("  Test Summary\n");
    printf("========================================\n");
    printf("Total:  %d\n", total_tests);
    printf("Passed: %d\n", total_passed);
    printf("Failed: %d\n", total_failed);
    printf("========================================\n");
    
    return (total_failed == 0) ? 0 : 1;
}