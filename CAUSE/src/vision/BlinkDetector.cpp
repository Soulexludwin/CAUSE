#include "vision/BlinkDetector.h"
#include <cmath>
#include <opencv2/core.hpp>

namespace cause {

static float dist(const cv::Point2f& a, const cv::Point2f& b) { return std::hypot(a.x - b.x, a.y - b.y); }

// EAR = (|p2-p6| + |p3-p5|) / (2 |p1-p4|), com p1..p6 = 6 pontos do olho.
float BlinkDetector::ear(const Landmarks& lm, int f) {
    const auto& p = lm.p;
    float v = dist(p[f + 1], p[f + 5]) + dist(p[f + 2], p[f + 4]);
    float h = 2.f * dist(p[f], p[f + 3]);
    return h > 0 ? v / h : 0.f;
}

void BlinkDetector::step(EyeState& s, float e) {
    if (!s.closed && e < closedT_) { s.closed = true; s.fired = false; s.since = Clock::now(); }
    else if (s.closed && e > openT_) { s.closed = false; s.fired = false; }   // histerese
}

BlinkEvent BlinkDetector::update(const Landmarks& lm) {
    if (!lm.valid) return BlinkEvent::None;
    earR_ = ear(lm, lm::RIGHT_EYE);   // olho direito do usuário
    earL_ = ear(lm, lm::LEFT_EYE);    // olho esquerdo do usuário
    step(right_, earR_);
    step(left_, earL_);

    auto held = [&](EyeState& s) {
        return s.closed && !s.fired &&
               std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - s.since).count() >= minMs_;
    };
    if (held(left_) && !right_.closed)  { left_.fired = true;  return BlinkEvent::LeftClick; }
    if (held(right_) && !left_.closed)  { right_.fired = true; return BlinkEvent::RightClick; }
    return BlinkEvent::None;
}

}
