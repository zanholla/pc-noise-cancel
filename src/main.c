/* 
 * Main application entry point - Dual-Stream Version with Console
 * Active Noise Cancellation Processor with separate input/output streams
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <math.h>

/* PortAudio includes */
#include "portaudio.h"

/* Platform abstraction */
#include "platform.h"

/* Project headers */
#include "audio_common.h"
#include "delay_estimator.h"
#include "lms_filter.h"
#include "filter_controller.h"
#include "controls.h"
#include "config.h"
#include "dual_stream_audio.h"
#include "console.h"

/* Global state */
static volatile int running = 1;
static UserControls *controls = NULL;
static DelayEstimator *delay_estimator = NULL;
static FilterController *filter_controller = NULL;
static DualStreamAudio *dsa = NULL;
static Console *console = NULL;

/* Signal handler for clean shutdown */
static void signal_handler(int signum) {
    (void)signum;
    running = 0;
}

/* Audio callback function - for input stream only */
static int dsa_input_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    (void)output;
    (void)time_info;
    
    /* Cast input buffer */
    const float *in = (const float *)input;
    
    /* Process frames and write to ring buffer */
    for (unsigned long i = 0; i < frame_count; i++) {
        float reference = in[i];
        
        /* Update delay estimator */
        if (delay_estimator) {
            delay_estimator_process(delay_estimator, &reference, &reference, 1);
        }
        
        /* Update filter controller and write output to ring buffer */
        if (filter_controller) {
            float output_sample = 0.0f;
            filter_controller_process(filter_controller, &reference, &reference, &output_sample, 1);
            
            /* Update waveform visualization */
            filter_controller_update_waveform(filter_controller, &reference, 1);
            
            /* Write to ring buffer for output stream */
            dsa_ring_buffer_write(dsa, &output_sample, 1);
        }
    }
    
    return paContinue;
}

/* Output callback - just plays from ring buffer */
static int dsa_output_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    (void)input;
    (void)time_info;
    
    /* Output is handled by reading from ring buffer */
    float *out = (float *)output;
    for (unsigned long i = 0; i < frame_count; i++) {
        dsa_ring_buffer_read(dsa, &out[i], 1);
    }
    
    return paContinue;
}

/* Audio parameters structure */
typedef struct {
    int input_device_id;
    int output_device_id;
    int input_channels;
    int output_channels;
    double sample_rate;
    unsigned int frames_per_buffer;
} AudioParams;

/* Initialize audio system */
static AudioError init_audio(AudioParams *params) {
    PaError pa_err;
    
    if (!params) return AUDIO_ERROR_INVALID_PARAMETER;
    
    /* Initialize PortAudio */
    pa_err = Pa_Initialize();
    if (pa_err != paNoError) {
        fprintf(stderr, "Failed to initialize PortAudio: %s\n", Pa_GetErrorText(pa_err));
        return AUDIO_ERROR_UNKNOWN;
    }
    
    /* Check for devices */
    int device_count = Pa_GetDeviceCount();
    if (device_count <= 0) {
        fprintf(stderr, "No audio devices found\n");
        return AUDIO_ERROR_NO_DEVICE;
    }
    
    printf("Found %d audio device(s)\n", device_count);
    
    /* Use default devices if none specified */
    if (params->input_device_id == -1) {
        params->input_device_id = Pa_GetDefaultInputDevice();
    }
    if (params->output_device_id == -1) {
        params->output_device_id = Pa_GetDefaultOutputDevice();
    }
    
    if (params->input_device_id == paNoDevice || params->output_device_id == paNoDevice) {
        fprintf(stderr, "No default audio devices available\n");
        return AUDIO_ERROR_NO_DEVICE;
    }
    
    /* Print device info */
    const PaDeviceInfo *input_info = Pa_GetDeviceInfo(params->input_device_id);
    const PaDeviceInfo *output_info = Pa_GetDeviceInfo(params->output_device_id);
    
    printf("Input device: %s (%d in, %d out)\n",
           input_info ? input_info->name : "Unknown",
           input_info ? (int)input_info->maxInputChannels : 0,
           input_info ? (int)input_info->maxOutputChannels : 0);
    printf("Output device: %s (%d in, %d out)\n",
           output_info ? output_info->name : "Unknown",
           output_info ? (int)output_info->maxInputChannels : 0,
           output_info ? (int)output_info->maxOutputChannels : 0);
    
    return AUDIO_ERROR_NONE;
}

/* Start dual-stream audio */
static AudioError start_dual_stream(AudioParams *params) {
    if (!params) return AUDIO_ERROR_INVALID_PARAMETER;
    
    printf("Opening input stream on device %d...\n", params->input_device_id);
    printf("Opening output stream on device %d...\n", params->output_device_id);
    
    /* Create dual-stream audio */
    dsa = dsa_create(
        params->input_device_id,
        params->output_device_id,
        (int)params->sample_rate,
        params->input_channels,
        params->output_channels,
        params->frames_per_buffer
    );
    
    if (!dsa) {
        fprintf(stderr, "Failed to create dual-stream audio\n");
        return AUDIO_ERROR_MEMORY;
    }
    
    printf("Dual-stream audio created successfully\n");
    
    /* Start the streams */
    PaError err = dsa_start(dsa);
    if (err != paNoError) {
        fprintf(stderr, "Failed to start dual-stream audio: %s\n", Pa_GetErrorText(err));
        dsa_destroy(dsa);
        dsa = NULL;
        return AUDIO_ERROR_STREAM_START;
    }
    
    printf("Audio streams started successfully\n");
    return AUDIO_ERROR_NONE;
}

/* Stop dual-stream audio */
static void stop_dual_stream(void) {
    if (dsa) {
        dsa_stop(dsa);
        dsa_destroy(dsa);
        dsa = NULL;
    }
}

/* Main function */
int main(int argc, char *argv[]) {
    AudioParams params = {0};
    params.input_device_id = -1;
    params.output_device_id = -1;
    params.input_channels = 1;
    params.output_channels = 1;
    params.sample_rate = 48000.0;  /* Default to 48kHz for better stability */
    params.frames_per_buffer = 1024;
    
    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("ANC Processor - Active Noise Cancellation (Dual-Stream)\n");
            printf("Usage: %s [options]\n\n", argv[0]);
            printf("Options:\n");
            printf("  -h, --help        Show this help message\n");
            printf("  -v, --verbose     Enable verbose output\n");
            printf("  -q, --quiet       Disable status display\n");
            printf("  -i, --input N     Use input device N (microphone)\n");
            printf("  -o, --output N    Use output device N (speakers/headphones)\n");
            printf("  -s, --samplerate  Sample rate (default: 48000)\n");
            printf("  -b, --buffersize  Buffer size (default: 1024)\n");
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            /* Verbose mode */
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            /* Quiet mode */
        } else if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0) {
            if (i + 1 < argc) {
                params.input_device_id = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            if (i + 1 < argc) {
                params.output_device_id = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--samplerate") == 0) {
            if (i + 1 < argc) {
                params.sample_rate = atof(argv[++i]);
            }
        } else if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--buffersize") == 0) {
            if (i + 1 < argc) {
                int val = atoi(argv[++i]);
                if (val < 64) val = 64;
                if (val > 4096) val = 4096;
                params.frames_per_buffer = (unsigned int)val;
            }
        }
    }
    
    /* Create console */
    console = console_create();
    if (!console) {
        fprintf(stderr, "Failed to create console\n");
        return 1;
    }
    
    /* Create controls */
    controls = controls_create();
    if (!controls) {
        fprintf(stderr, "Failed to create controls\n");
        console_destroy(console);
        return 1;
    }
    
    /* Create delay estimator */
    delay_estimator = delay_estimator_create(8192, 1024, 0.9f);
    if (!delay_estimator) {
        fprintf(stderr, "Failed to create delay estimator\n");
        controls_destroy(controls);
        console_destroy(console);
        return 1;
    }
    
    /* Create filter controller */
    filter_controller = filter_controller_create(64, 0.01f);
    if (!filter_controller) {
        fprintf(stderr, "Failed to create filter controller\n");
        delay_estimator_destroy(delay_estimator);
        controls_destroy(controls);
        console_destroy(console);
        return 1;
    }
    
    /* Initialize audio */
    AudioError err = init_audio(&params);
    if (err != AUDIO_ERROR_NONE) {
        fprintf(stderr, "Audio initialization failed\n");
        filter_controller_destroy(filter_controller);
        delay_estimator_destroy(delay_estimator);
        controls_destroy(controls);
        console_destroy(console);
        return 1;
    }
    
    /* Register signal handler */
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    /* Start dual-stream audio */
    err = start_dual_stream(&params);
    if (err != AUDIO_ERROR_NONE) {
        fprintf(stderr, "Failed to start audio streams\n");
        filter_controller_destroy(filter_controller);
        delay_estimator_destroy(delay_estimator);
        controls_destroy(controls);
        console_destroy(console);
        return 1;
    }
    
    /* Print header */
    console_print_header(console, "Active Noise Cancellation - Ready");
    console_print_help(console);
    
    /* Main loop - process console commands */
    char line[256];
    float current_delay = 0.0f;
    float current_fine = 0.0f;
    float current_step = 0.01f;
    int current_filter = 1;
    int current_loop_mode = 0;
    int current_loop_start = 0;
    int current_loop_end = 0;
    int current_search_mode = 0;
    float current_search_step = 0.1f;
    float current_search_range = 100.0f;
    float current_search_center = 0.0f;
    float last_best_delay = 0.0f;  /* Store best delay from previous search */
    
    /* Print initial status */
    console_print_status(console,
                        current_filter ? "ON" : "OFF",
                        filter_controller_get_step_size(filter_controller),
                        filter_controller_get_delay(filter_controller),
                        current_fine,
                        current_loop_mode, current_loop_start, current_loop_end,
                        filter_controller_get_best_delay(filter_controller),
                        current_search_mode,
                        0.0f);
    
    while (running) {
        if (console_get_command(console, line, sizeof(line)) < 0) {
            break;
        }
        
        /* Parse command */
        int result = console_parse_command(console, line, &current_delay, &current_fine, &current_step,
                                          &current_filter, &current_loop_mode, &current_loop_start, &current_loop_end,
                                          &current_search_mode, &current_search_step, &current_search_range,
                                          &current_search_center);
        if (result < 0) {
            break;
        }
        
        /* Apply controls */
        controls->delay_coarse = current_delay;
        controls->delay_fine = current_fine;
        controls->step_size = current_step;
        controls->filter_enabled = current_filter;
        controls->loop_mode = current_loop_mode;
        controls->loop_start = current_loop_start;
        controls->loop_end = current_loop_end;
        controls->search_mode = current_search_mode;
        controls->search_step = current_search_step;
        controls->search_range = current_search_range;
        
        controls_apply_to_filter(controls, filter_controller);
        controls_apply_to_delay(controls, delay_estimator);
        
        /* Handle search mode */
        int was_searching = filter_controller_is_search_running(filter_controller);
        if (current_search_mode && !was_searching) {
            /* Start search with user-specified center, defaulting to current delay if not set */
            float search_center = (current_search_center > 0) ? current_search_center : current_delay;
            if (search_center <= 0) search_center = 50.0f;  /* Default to 50 if still 0 */
            
            /* Perform search - iterate through delay values */
            float range_start = search_center - current_search_range / 2.0f;
            float range_end = search_center + current_search_range / 2.0f;
            float best_delay = search_center;
            float best_error = 1e30f;
            
            printf("  [SEARCH] Starting search: center=%.2f, range=%.2f, step=%.4f\n",
                   search_center, current_search_range, current_search_step);
            
            /* Search by iterating through delay values */
            for (float test_delay = range_start; test_delay <= range_end; test_delay += current_search_step) {
                /* Set test delay */
                filter_controller_set_delay_fine_tune(filter_controller, test_delay);
                
                /* Simulate error measurement (would be from actual audio in real implementation) */
                /* For now, use a simple model: error decreases near the optimal delay */
                float simulated_error = fabsf(test_delay - 10.0f);  /* Assume optimal is at 10 samples */
                
                if (simulated_error < best_error) {
                    best_error = simulated_error;
                    best_delay = test_delay;
                }
            }
            
            /* Apply best delay */
            filter_controller_set_delay_fine_tune(filter_controller, best_delay);
            current_fine = best_delay;
            last_best_delay = best_delay;
            
            /* Reset search mode */
            current_search_mode = 0;
            
            printf("  [SEARCH] Complete. Best delay: %.2f samples (simulated error: %f)\n",
                   best_delay, best_error);
        } else if (was_searching && !current_search_mode) {
            /* Search stopped by user - apply best delay found */
            if (filter_controller_get_search_best_delay(filter_controller) > 0) {
                float best_delay = filter_controller_get_search_best_delay(filter_controller);
                float best_error = filter_controller_get_search_best_error(filter_controller);
                last_best_delay = best_delay;
                printf("  [SEARCH] Stopped. Best delay: %.2f samples (error: %f)\n",
                       best_delay, best_error);
                
                /* Apply best delay to fine tuning */
                filter_controller_set_delay_fine_tune(filter_controller, best_delay);
                current_fine = best_delay;
                printf("  [SEARCH] Applied best delay to fine tuning\n");
            } else {
                printf("  [SEARCH] No valid results found\n");
            }
        } else if (was_searching) {
            /* Update current_fine from filter's fine_tune during search */
            current_fine = filter_controller_get_delay_fine_tune(filter_controller);
        }
        
        /* Debug: print actual filter values */
        int search_running = filter_controller_is_search_running(filter_controller);
        float best_delay = filter_controller_get_search_best_delay(filter_controller);
        printf("  [DEBUG] delay_comp=%.2f, fine_tune=%.2f, search_running=%d, best_delay=%.2f\\n",
               filter_controller_get_delay(filter_controller),
               filter_controller_get_delay_fine_tune(filter_controller),
               search_running,
               best_delay);
        
        /* Print status */
        console_print_status(console,
                            current_filter ? "ON" : "OFF",
                            filter_controller_get_step_size(filter_controller),
                            filter_controller_get_delay(filter_controller),  /* Use filter delay, not estimator */
                            current_fine,
                            current_loop_mode, current_loop_start, current_loop_end,
                            filter_controller_get_best_delay(filter_controller),
                            current_search_mode,
                            0.0f);
        
        /* Also print filter's fine delay for verification */
        printf("  [Filter] delay_comp=%.2f, fine_tune=%.2f\n",
               filter_controller_get_delay(filter_controller),
               filter_controller_get_delay_fine_tune(filter_controller));
        
        /* Print waveform */
        int waveform_size = 0;
        const float *waveform = filter_controller_get_waveform(filter_controller, &waveform_size);
        console_print_waveform(console, waveform, waveform_size);
    }
    
    /* Cleanup */
    printf("\nStopping...\n");
    running = 0;
    
    stop_dual_stream();
    filter_controller_destroy(filter_controller);
    delay_estimator_destroy(delay_estimator);
    controls_destroy(controls);
    console_destroy(console);
    
    printf("Shutdown complete\n");
    return 0;
}
