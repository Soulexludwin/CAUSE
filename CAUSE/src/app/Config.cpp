#include "app/Config.h"
#include "util/Logger.h"
#include <fstream>
#include <nlohmann/json.hpp>

namespace cause {

Config Config::load(const std::string& path) {
    Config c;
    std::ifstream f(path);
    if (!f) { logWarn("config.json não encontrado, usando padrões: " + path); return c; }
    try {
        nlohmann::json j; f >> j;
        c.camera_index   = j.value("camera_index", c.camera_index);
        c.mirror         = j.value("mirror", c.mirror);
        c.landmark_model = j.value("landmark_model", c.landmark_model);
        c.pointer_source = j.value("pointer_source", c.pointer_source);
        if (j.contains("pointer")) {
            auto& p = j["pointer"];
            c.dead_zone        = p.value("dead_zone", c.dead_zone);
            c.max_speed_px     = p.value("max_speed_px", c.max_speed_px);
            c.smoothing_alpha  = p.value("smoothing_alpha", c.smoothing_alpha);
            c.neutral_scale_px = p.value("neutral_scale_px", c.neutral_scale_px);
        }
        if (j.contains("blink")) {
            auto& b = j["blink"];
            c.ear_closed   = b.value("ear_closed", c.ear_closed);
            c.ear_open     = b.value("ear_open", c.ear_open);
            c.blink_min_ms = b.value("min_ms", c.blink_min_ms);
        }
        if (j.contains("mouth")) {
            auto& m = j["mouth"];
            c.mar_open  = m.value("mar_open", c.mar_open);
            c.mar_close = m.value("mar_close", c.mar_close);
        }
        if (j.contains("voice")) {
            auto& v = j["voice"];
            c.voice_enabled    = v.value("enabled", c.voice_enabled);
            c.voice_model_path = v.value("model_path", c.voice_model_path);
            c.sample_rate      = v.value("sample_rate", c.sample_rate);
        }
    } catch (const std::exception& e) {
        logError(std::string("Erro lendo config.json: ") + e.what());
    }
    return c;
}

}
