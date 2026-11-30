#include "audio/SpeechRecognizer.h"
#include "util/Logger.h"

#ifdef CAUSE_WITH_AUDIO
#include <vosk_api.h>
#include <nlohmann/json.hpp>

namespace cause {

bool SpeechRecognizer::start(const std::string& modelPath, int sampleRate, TextCallback cb) {
    onText_ = std::move(cb);
    vosk_set_log_level(-1);
    model_ = vosk_model_new(modelPath.c_str());
    if (!model_) { logError("Vosk: modelo não encontrado em " + modelPath); return false; }
    rec_ = vosk_recognizer_new(static_cast<VoskModel*>(model_), (float)sampleRate);
    running_ = true;
    thread_ = std::thread(&SpeechRecognizer::worker, this);
    return capture_.start(sampleRate, [this](const int16_t* d, size_t n) {
        std::lock_guard<std::mutex> lk(m_);
        q_.emplace(d, d + n);
        cv_.notify_one();
    });
}

void SpeechRecognizer::worker() {
    while (running_) {
        std::vector<int16_t> chunk;
        {
            std::unique_lock<std::mutex> lk(m_);
            cv_.wait(lk, [&] { return !q_.empty() || !running_; });
            if (!running_) break;
            chunk = std::move(q_.front()); q_.pop();
        }
        auto* rec = static_cast<VoskRecognizer*>(rec_);
        if (vosk_recognizer_accept_waveform_s(rec, chunk.data(), (int)chunk.size())) {
            try {
                auto j = nlohmann::json::parse(vosk_recognizer_result(rec));
                std::string t = j.value("text", "");
                if (!t.empty() && onText_) onText_(t);
            } catch (...) {}
        }
    }
}

void SpeechRecognizer::stop() {
    capture_.stop();
    running_ = false;
    cv_.notify_all();
    if (thread_.joinable()) thread_.join();
    if (rec_) { vosk_recognizer_free(static_cast<VoskRecognizer*>(rec_)); rec_ = nullptr; }
    if (model_) { vosk_model_free(static_cast<VoskModel*>(model_)); model_ = nullptr; }
}

SpeechRecognizer::~SpeechRecognizer() { stop(); }
}
#else
namespace cause {
bool SpeechRecognizer::start(const std::string&, int, TextCallback) { logWarn("Voz desabilitada no build"); return false; }
void SpeechRecognizer::worker() {}
void SpeechRecognizer::stop() {}
SpeechRecognizer::~SpeechRecognizer() {}
}
#endif
