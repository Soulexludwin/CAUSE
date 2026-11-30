#include "audio/AudioCapture.h"
#include "util/Logger.h"

#ifdef CAUSE_WITH_AUDIO
#include <portaudio.h>

namespace cause {

static int paCallback(const void* in, void*, unsigned long frames,
                      const PaStreamCallbackTimeInfo*, PaStreamCallbackFlags, void* user) {
    auto* self = static_cast<AudioCapture::Callback*>(user);
    if (in && *self) (*self)(static_cast<const int16_t*>(in), frames);
    return paContinue;
}

bool AudioCapture::start(int sampleRate, Callback cb) {
    cb_ = std::move(cb);
    if (Pa_Initialize() != paNoError) { logError("PortAudio: falha ao inicializar"); return false; }
    PaStream* s = nullptr;
    PaError e = Pa_OpenDefaultStream(&s, 1, 0, paInt16, sampleRate, 4000, paCallback, &cb_);
    if (e != paNoError) { logError(std::string("PortAudio: ") + Pa_GetErrorText(e)); return false; }
    stream_ = s;
    return Pa_StartStream(s) == paNoError;
}

void AudioCapture::stop() {
    if (!stream_) return;
    Pa_StopStream(static_cast<PaStream*>(stream_));
    Pa_CloseStream(static_cast<PaStream*>(stream_));
    Pa_Terminate();
    stream_ = nullptr;
}

AudioCapture::~AudioCapture() { stop(); }
}
#else
namespace cause {
bool AudioCapture::start(int, Callback) { logWarn("Áudio desabilitado no build (CAUSE_ENABLE_AUDIO=OFF)"); return false; }
void AudioCapture::stop() {}
AudioCapture::~AudioCapture() {}
}
#endif
