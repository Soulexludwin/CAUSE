#pragma once
#include "app/Config.h"
#include "audio/CommandParser.h"
#include "audio/SpeechRecognizer.h"
#include "input/KeyboardController.h"
#include "input/MouseController.h"
#include "util/Smoothing.h"
#include "vision/BlinkDetector.h"
#include "vision/Camera.h"
#include "vision/FaceTracker.h"
#include "vision/MouthDetector.h"
#include "vision/PointerSource.h"
#include <atomic>
#include <memory>

namespace cause {

class Application {
public:
    int run();
private:
    bool init();
    void handleVoice(const std::string& text);
    void drawDebug(cv::Mat& frame, const Landmarks& lm);

    Config cfg_;
    Camera camera_;
    FaceTracker tracker_;
    std::unique_ptr<PointerSource> pointer_;
    std::unique_ptr<BlinkDetector> blink_;
    std::unique_ptr<MouthDetector> mouth_;
    ExpSmoother smoother_{0.35f};
    MouseController mouse_;
    KeyboardController keyboard_;
    CommandParser parser_;
    SpeechRecognizer speech_;
    std::atomic<bool> mouseEnabled_{false};   // começa DESLIGADO por segurança
    Landmarks last_;
};

}
