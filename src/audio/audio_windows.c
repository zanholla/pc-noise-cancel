/* 
 * Audio implementation for Windows (WASAPI/DirectSound)
 * Uses PortAudio for cross-platform audio I/O
 */

#include <portaudio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "audio_common.h"

/* Convert PortAudio error to our error code */
static AudioError pa_to_audio_error(PaError err) {
    switch(err) {
        case paNoError: return AUDIO_ERROR_NONE;
        case paInvalidDevice: return AUDIO_ERROR_NO_DEVICE;
        case paInvalidSampleRate: return AUDIO_ERROR_INVALID_PARAMETER;
        case paUnanticipatedHostError: return AUDIO_ERROR_UNKNOWN;
        default: return AUDIO_ERROR_UNKNOWN;
    }
}

/* Initialize PortAudio */
AudioError audio_init(void) {
    PaError err = Pa_Initialize();
    return pa_to_audio_error(err);
}

/* Terminate PortAudio */
void audio_term(void) {
    Pa_Terminate();
}
