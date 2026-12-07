/* 
 * Configuration management
 * Saves and loads settings from disk
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>

/* Configuration structure */
typedef struct {
    float delay_coarse;
    float delay_fine;
    float step_size;
    int filter_enabled;
    int auto_delay;
    float amplitude;
    int verbose;
} Config;

/* Configuration file paths */
#define CONFIG_DIR ".pcnoisecancel"
#define CONFIG_FILE "config.json"

/* Load configuration from file */
int config_load(Config *config, const char *filepath);

/* Save configuration to file */
int config_save(const Config *config, const char *filepath);

/* Get default configuration */
void config_defaults(Config *config);

/* Configuration keys */
#define KEY_DELAY_COARSE "delay_coarse"
#define KEY_DELAY_FINE "delay_fine"
#define KEY_STEP_SIZE "step_size"
#define KEY_FILTER_ENABLED "filter_enabled"
#define KEY_AUTO_DELAY "auto_delay"
#define KEY_AMPLITUDE "amplitude"
#define KEY_VERBOSE "verbose"

#endif /* CONFIG_H */