#pragma once
#include <string>

namespace cause {

struct Config {
    int camera_index = 0;
    bool mirror = true;
    std::string landmark_model = "models/shape_predictor_68_face_landmarks.dat";
    std::string pointer_source = "nose";   // nose | tongue | gaze

    float dead_zone = 0.06f;
    float max_speed_px = 25.f;
    float smoothing_alpha = 0.35f;
    float neutral_scale_px = 40.f;

    float ear_closed = 0.20f, ear_open = 0.25f;
    int blink_min_ms = 350;
    float mar_open = 0.45f, mar_close = 0.30f;

    bool voice_enabled = false;
    std::string voice_model_path = "models/vosk-model-small-pt-0.3";
    int sample_rate = 16000;

    static Config load(const std::string& path);   // usa padrões se o arquivo faltar
};

}
