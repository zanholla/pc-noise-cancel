/* 
 * Simple test to verify filter delay settings
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "portaudio.h"
#include "filter_controller.h"
#include "lms_filter.h"

int main(void) {
    printf("=== Filter Delay Test ===\n\n");
    
    /* Create filter controller */
    FilterController *filter = filter_controller_create(64, 0.01f);
    if (!filter) {
        printf("Failed to create filter\n");
        return 1;
    }
    
    printf("Initial state:\n");
    printf("  delay_compensation = %.2f\n", filter_controller_get_delay(filter));
    printf("  delay_fine_tune = %.2f\n", filter_controller_get_delay_fine_tune(filter));
    printf("\n");
    
    /* Test setting delay */
    printf("Setting delay to 100 samples...\n");
    filter_controller_set_delay(filter, 100.0f);
    printf("  delay_compensation = %.2f\n", filter_controller_get_delay(filter));
    printf("\n");
    
    /* Test setting fine delay */
    printf("Setting fine delay to 5.5 samples...\n");
    filter_controller_set_delay_fine_tune(filter, 5.5f);
    printf("  delay_fine_tune = %.2f\n", filter_controller_get_delay_fine_tune(filter));
    printf("\n");
    
    /* Test setting step size */
    printf("Setting step size to 0.02...\n");
    filter_controller_set_step_size(filter, 0.02f);
    printf("  step_size = %.6f\n", filter_controller_get_step_size(filter));
    printf("\n");
    
    /* Test loop mode */
    printf("Enabling loop mode with range [1000-5000]...\n");
    filter_controller_enable_loop_mode(filter, 1);
    filter_controller_set_loop_range(filter, 1000, 5000);
    printf("  loop_mode = %d\n", filter_controller_get_loop_mode(filter));
    printf("\n");
    
    /* Test search */
    printf("Starting search with range=200, step=0.5...\n");
    filter_controller_start_search(filter, 200.0f, 0.5f);
    printf("  search started\n");
    printf("\n");
    
    printf("=== Test Complete ===\n");
    
    filter_controller_destroy(filter);
    return 0;
}
