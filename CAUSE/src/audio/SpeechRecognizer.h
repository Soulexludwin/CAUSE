#pragma once
#include "audio/AudioCapture.h"
#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

namespace cause {

// Vosk offline. O áudio chega na thread do PortAudio, vai para uma fila,
// e uma thread própria faz o reconhecimento (nunca trava o cursor).
class SpeechRecognizer {
public:
    using TextCallback = std::function<void(const std::string& utf8)>;
    ~SpeechRecognizer();
    bool start(const std::string& modelPath, int sampleRate, TextCallback onFinalText);
    void stop();
private:
    void worker();
    AudioCapture capture_;
    std::thread thread_;
    std::atomic<bool> running_{false};
    std::mutex m_;
    std::condition_variable cv_;
    std::queue<std::vector<int16_t>> q_;
    TextCallback onText_;
    void* model_ = nullptr;
    void* rec_ = nullptr;
};

}
