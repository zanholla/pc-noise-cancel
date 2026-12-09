/* 
 * Main application entry point
 * Active Noise Cancellation Processor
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

/* Global state */
static volatile int running = 1;
static UserControls *controls = NULL;
static DelayEstimator *delay_estimator = NULL;
static FilterController *filter_controller = NULL;
static float *reference_buffer = NULL;
static float *error_buffer = NULL;

/* Signal handler for clean shutdown */
static void signal_handler(int signum) {
    (void)signum;
    running = 0;
}

/* Audio callback function */
static int audio_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    (void)time_info;
    (void)user_data;
    
    if (status_flags & (paInputOverflow | paOutputUnderflow)) {
        /* Buffer overrun/underrun detected */
        fprintf(stderr, "Audio buffer issue detected\n");
    }
    
    /* Cast input/output buffers */
    const float *in = (const float *)input;
    float *out = (float *)output;
    
    /* Process frames */
    for (unsigned long i = 0; i < frame_count; i++) {
        /* Input is reference microphone (mono) */
        float reference = in[i];
        
        /* Error signal (what comes back from headphones/mic) */
        float error = in[i];  /* For now, use same signal */
        
        /* Update delay estimator */
        if (delay_estimator) {
            delay_estimator_process(delay_estimator, &reference, &error, 1);
        }
        
        /* Update filter controller */
        if (filter_controller) {
            float output_sample = 0.0f;
            filter_controller_process(filter_controller, &reference, &error, &output_sample, 1);
            
            /* Output the processed signal */
            out[i] = output_sample;
        } else {
            /* Pass through */
            out[i] = 0.0f;
        }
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

/* Start audio stream */
static AudioError start_audio_stream(AudioParams *params) {
    PaError pa_err;
    PaStream *stream;
    PaStreamParameters input_params, output_params;
    
    if (!params) return AUDIO_ERROR_INVALID_PARAMETER;
    
    /* Set up input parameters */
    input_params.device = params->input_device_id;
    input_params.channelCount = 1;  /* Mono */
    input_params.sampleFormat = paFloat32;
    input_params.suggestedLatency = 0.05;  /* 50ms latency for Windows compatibility */
    input_params.hostApiSpecificStreamInfo = NULL;
    
    /* Set up output parameters */
    output_params.device = params->output_device_id;
    output_params.channelCount = 1;  /* Mono */
    output_params.sampleFormat = paFloat32;
    output_params.suggestedLatency = 0.05;  /* 50ms latency for Windows compatibility */
    output_params.hostApiSpecificStreamInfo = NULL;
    
    /* Open stream */
    pa_err = Pa_OpenStream(
        &stream,
        &input_params,
        &output_params,
        params->sample_rate,
        params->frames_per_buffer,
        paNoFlag,
        audio_callback,
        NULL
    );
    
    if (pa_err != paNoError) {
        fprintf(stderr, "Failed to open audio stream: %s\n", Pa_GetErrorText(pa_err));
        return AUDIO_ERROR_STREAM_OPEN;
    }
    
    /* Start stream */
    pa_err = Pa_StartStream(stream);
    if (pa_err != paNoError) {
        fprintf(stderr, "Failed to start audio stream: %s\n", Pa_GetErrorText(pa_err));
        Pa_CloseStream(stream);
        return AUDIO_ERROR_STREAM_START;
    }
    
    printf("Audio stream started at %.1f Hz\n", params->sample_rate);
    return AUDIO_ERROR_NONE;
}

/* Stop audio stream */
static void stop_audio_stream(PaStream *stream) {
    if (stream) {
        Pa_StopStream(stream);
        Pa_CloseStream(stream);
    }
}

/* Print help */
static void print_help(const char *prog_name) {
    printf("ANC Processor - Active Noise Cancellation\n");
    printf("Usage: %s [options]\n\n", prog_name);
    printf("Options:\n");
    printf("  -h, --help        Show this help message\n");
    printf("  -v, --verbose     Enable verbose output\n");
    printf("  -q, --quiet       Disable status display\n");
    printf("  -i, --input N     Use input device N\n");
    printf("  -o, --output N    Use output device N\n");
    printf("  -s, --samplerate  Sample rate (default: 44100)\n");
    printf("  -b, --buffersize  Buffer size (default: 512)\n");
}

/* Main function */
int main(int argc, char *argv[]) {
    AudioParams params = {0};
    params.input_device_id = -1;
    params.output_device_id = -1;
    params.input_channels = 1;
    params.output_channels = 1;
    params.sample_rate = 44100.0;
    params.frames_per_buffer = 512;  /* Increased from 256 for better Windows compatibility */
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
                /* Clamp buffer size to reasonable range (64-2048) */
                if (val < 64) val = 64;
                if (val > 2048) val = 2048;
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
    
    /* Start audio stream */
    PaStream *stream = NULL;
    err = start_audio_stream(&params);
    if (err != AUDIO_ERROR_NONE) {
        fprintf(stderr, "Failed to start audio stream\n");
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
    
    stop_audio_stream(stream);
    filter_controller_destroy(filter_controller);
    delay_estimator_destroy(delay_estimator);
    controls_destroy(controls);
    audio_term();
    
    printf("Shutdown complete\n");
    return 0;
}
