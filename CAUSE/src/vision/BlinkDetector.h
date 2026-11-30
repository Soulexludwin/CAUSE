#pragma once
#include "vision/FaceTracker.h"
#include <chrono>

namespace cause {

enum class BlinkEvent { None, LeftClick, RightClick };

// Dispara clique quando UM olho fica fechado por >= min_ms enquanto o outro está aberto.
// (Piscadas naturais, com os dois olhos, são ignoradas.)
class BlinkDetector {
public:
    BlinkDetector(float earClosed, float earOpen, int minMs)
        : closedT_(earClosed), openT_(earOpen), minMs_(minMs) {}
    BlinkEvent update(const Landmarks& lm);
    static float ear(const Landmarks& lm, int first);
    float lastLeftEar() const { return earL_; }
    float lastRightEar() const { return earR_; }
private:
    using Clock = std::chrono::steady_clock;
    struct EyeState { bool closed = false; bool fired = false; Clock::time_point since; };
    void step(EyeState& s, float ear);
    float closedT_, openT_; int minMs_;
    EyeState left_, right_;
    float earL_ = 0, earR_ = 0;
};

}
