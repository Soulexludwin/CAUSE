#pragma once
#include <cstdint>
#include <functional>

namespace cause {

// Captura o microfone (PortAudio) em mono/16-bit e entrega blocos via callback.
// Só é compilado com -DCAUSE_ENABLE_AUDIO=ON.
class AudioCapture {
public:
    using Callback = std::function<void(const int16_t*, size_t)>;
    ~AudioCapture();
    bool start(int sampleRate, Callback cb);
    void stop();
private:
    void* stream_ = nullptr;
    Callback cb_;
};

}
