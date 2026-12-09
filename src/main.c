/* 
 * Main application entry point - Dual-Stream Version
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

/* Global state */
static volatile int running = 1;
static UserControls *controls = NULL;
static DelayEstimator *delay_estimator = NULL;
static FilterController *filter_controller = NULL;
static DualStreamAudio *dsa = NULL;
static float *reference_buffer = NULL;
static float *error_buffer = NULL;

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
    
    if (status_flags & (paInputOverflow | paOutputUnderflow)) {
        if (controls && controls->verbose) {
            fprintf(stderr, "Audio buffer issue detected\n");
        }
    }
    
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
    
    if (status_flags & (paInputOverflow | paOutputUnderflow)) {
        if (controls && controls->verbose) {
            fprintf(stderr, "Audio buffer issue detected\n");
        }
    }
    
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

/* Print help */
static void print_help(const char *prog_name) {
    printf("ANC Processor - Active Noise Cancellation (Dual-Stream)\n");
    printf("Usage: %s [options]\n\n", prog_name);
    printf("Options:\n");
    printf("  -h, --help        Show this help message\n");
    printf("  -v, --verbose     Enable verbose output\n");
    printf("  -q, --quiet       Disable status display\n");
    printf("  -i, --input N     Use input device N (microphone)\n");
    printf("  -o, --output N    Use output device N (speakers/headphones)\n");
    printf("  -s, --samplerate  Sample rate (default: auto-detect)\n");
    printf("  -b, --buffersize  Buffer size (default: 1024)\n\n");
    printf("Windows Audio Setup for ANC:\n");
    printf("  For ambient noise cancellation with separate devices:\n");
    printf("  - Input: Your microphone device (captures ambient noise)\n");
    printf("  - Output: Your speakers/headphones (plays cancellation signal)\n");
    printf("  - The processor generates inverse signal to cancel noise\n\n");
    printf("  Example with USB mic and Realtek speakers:\n");
    printf("    %s -i 1 -o 14 -b 1024 -s 48000 -v\n\n", prog_name);
    printf("  For single headset device, use same device for input and output:\n");
    printf("    %s -i 14 -o 14 -b 1024 -s 48000\n\n", prog_name);
    printf("  Run: devs_test.exe\n");
    printf("  To see all available devices and their capabilities\n\n");
    printf("Examples:\n");
    printf("  %s -v\n", prog_name);
    printf("  %s -i 1 -o 14 -b 1024 -s 48000 -v\n", prog_name);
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
    int verbose = 0;
    
    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_help(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose = 1;
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            /* Quiet mode - disable status display */
            if (controls) controls->show_status = 0;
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
                /* Clamp buffer size to reasonable range (64-4096 for dual-stream) */
                if (val < 64) val = 64;
                if (val > 4096) val = 4096;
                params.frames_per_buffer = (unsigned int)val;
            }
        }
    }
    
    /* Create controls */
    controls = controls_create();
    if (!controls) {
        fprintf(stderr, "Failed to create controls\n");
        return 1;
    }
    controls->verbose = verbose;
    
    /* Create delay estimator */
    delay_estimator = delay_estimator_create(8192, 1024, 0.9f);
    if (!delay_estimator) {
        fprintf(stderr, "Failed to create delay estimator\n");
        controls_destroy(controls);
        return 1;
    }
    
    /* Create filter controller */
    filter_controller = filter_controller_create(64, 0.01f);
    if (!filter_controller) {
        fprintf(stderr, "Failed to create filter controller\n");
        delay_estimator_destroy(delay_estimator);
        controls_destroy(controls);
        return 1;
    }
    
    /* Initialize audio */
    AudioError err = init_audio(&params);
    if (err != AUDIO_ERROR_NONE) {
        fprintf(stderr, "Audio initialization failed\n");
        filter_controller_destroy(filter_controller);
        delay_estimator_destroy(delay_estimator);
        controls_destroy(controls);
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
        return 1;
    }
    
    printf("Starting ANC processing... Press Ctrl+C to stop\n");
    
    /* Main loop - process console commands */
    char line[256];
    while (running) {
        printf("> ");
        fflush(stdout);
        
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        
        /* Remove newline */
        size_t len = strlen(line);
        if (len > 0 && line[len-1] == '\n') {
            line[len-1] = '\0';
        }
        
        /* Process command */
        int result = controls_process_command(controls, line);
        if (result < 0) {
            break;
        }
        
        /* Apply controls to filter */
        controls_apply_to_filter(controls, filter_controller);
        controls_apply_to_delay(controls, delay_estimator);
        
        /* Print status if enabled */
        if (controls->show_status) {
            controls_print_status(controls, filter_controller, delay_estimator);
        }
    }
    
    /* Cleanup */
    printf("Stopping...\n");
    running = 0;
    
    stop_dual_stream();
    filter_controller_destroy(filter_controller);
    delay_estimator_destroy(delay_estimator);
    controls_destroy(controls);
    
    printf("Shutdown complete\n");
    return 0;
}
