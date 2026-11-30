#include "app/Application.h"
#include "util/Logger.h"
#include <cstdio>
#include "vision/GazeSource.h"
#include "vision/NoseSource.h"
#include "vision/TongueSource.h"

namespace cause {

bool Application::init() {
    cfg_ = Config::load("config/config.json");
    smoother_ = ExpSmoother(cfg_.smoothing_alpha);

    if (!camera_.open(cfg_.camera_index, cfg_.mirror)) { logError("Não foi possível abrir a webcam"); return false; }
    if (!tracker_.load(cfg_.landmark_model)) return false;

    if (cfg_.pointer_source == "tongue")    pointer_ = std::make_unique<TongueSource>();
    else if (cfg_.pointer_source == "gaze") pointer_ = std::make_unique<GazeSource>();
    else                                    pointer_ = std::make_unique<NoseSource>(cfg_.neutral_scale_px);
    logInfo(std::string("Fonte do ponteiro: ") + pointer_->name());

    blink_ = std::make_unique<BlinkDetector>(cfg_.ear_closed, cfg_.ear_open, cfg_.blink_min_ms);
    mouth_ = std::make_unique<MouthDetector>(cfg_.mar_open, cfg_.mar_close);

    if (cfg_.voice_enabled) {
        parser_.load("config/commands.json");
        speech_.start(cfg_.voice_model_path, cfg_.sample_rate,
                      [this](const std::string& t) { handleVoice(t); });
    }
    return true;
}

void Application::handleVoice(const std::string& text) {
    VoiceAction a = parser_.parse(text);
    switch (a.type) {
        case VoiceAction::Type_:      keyboard_.typeText(a.text); break;
        case VoiceAction::Launch:     keyboard_.launch(a.text); break;
        case VoiceAction::Shortcut:   keyboard_.shortcut(a.keys); break;
        case VoiceAction::Function:   if (a.text == "toggle_mouse") mouseEnabled_ = !mouseEnabled_; break;
        case VoiceAction::SwitchMode: logInfo(a.mode == VoiceMode::Dictation ? "Modo: ditado" : "Modo: comando"); break;
        default: break;
    }
}

void Application::drawDebug(cv::Mat& frame, const Landmarks& lm) {
    if (lm.valid) for (auto& p : lm.p) cv::circle(frame, p, 2, {0, 255, 0}, -1);
    std::string st = std::string("Mouse: ") + (mouseEnabled_ ? "LIGADO" : "desligado") +
                     "  [m] liga/desliga  [c] calibrar  [ESC] sai";
    cv::putText(frame, st, {10, 20}, cv::FONT_HERSHEY_SIMPLEX, 0.5, {255, 255, 255}, 1);
    char buf[96];
    std::snprintf(buf, sizeof buf, "EAR E/D: %.2f/%.2f  MAR: %.2f",
                  blink_->lastLeftEar(), blink_->lastRightEar(), mouth_->lastMar());
    cv::putText(frame, buf, {10, 40}, cv::FONT_HERSHEY_SIMPLEX, 0.5, {255, 255, 0}, 1);
}

int Application::run() {
    if (!init()) return 1;
    cv::Mat frame;
    while (camera_.read(frame)) {
        last_ = tracker_.track(frame);

        if (last_.valid && mouseEnabled_) {
            Vec2 off;
            if (pointer_->offset(last_, off)) {
                off = applyDeadZone(smoother_.update(off), cfg_.dead_zone);
                mouse_.moveRelative((int)(off.x * cfg_.max_speed_px), (int)(off.y * cfg_.max_speed_px));
            }
            switch (blink_->update(last_)) {
                case BlinkEvent::LeftClick:  mouse_.leftClick();  break;
                case BlinkEvent::RightClick: mouse_.rightClick(); break;
                default: break;
            }
            switch (mouth_->update(last_)) {
                case MouthEvent::Opened: mouse_.middleDown(); break;
                case MouthEvent::Closed: mouse_.middleUp();   break;
                default: break;
            }
        } else if (last_.valid) {
            blink_->update(last_);   // mantém os valores de debug atualizados
            mouth_->update(last_);
        }

        drawDebug(frame, last_);
        cv::imshow("CAUSE - debug", frame);
        int k = cv::waitKey(1);
        if (k == 27) break;
        if (k == 'c') { pointer_->calibrate(last_); smoother_.reset(); logInfo("Ponto neutro calibrado"); }
        if (k == 'm') { mouseEnabled_ = !mouseEnabled_; }
    }
    speech_.stop();
    return 0;
}

}
