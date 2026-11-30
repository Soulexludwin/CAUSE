#include "vision/MouthDetector.h"
#include <cmath>

namespace cause {

static float dist(const cv::Point2f& a, const cv::Point2f& b) { return std::hypot(a.x - b.x, a.y - b.y); }

// MAR (boca interna, pontos 60..67): média das 3 aberturas verticais / largura.
MouthEvent MouthDetector::update(const Landmarks& lm) {
    if (!lm.valid) return MouthEvent::None;
    const auto& p = lm.p;
    int b = lm::MOUTH_INNER;
    float v = dist(p[b + 1], p[b + 7]) + dist(p[b + 2], p[b + 6]) + dist(p[b + 3], p[b + 5]);
    float h = dist(p[b], p[b + 4]);
    mar_ = h > 0 ? v / (3.f * h) : 0.f;

    if (!open_ && mar_ > openT_)  { open_ = true;  return MouthEvent::Opened; }
    if (open_ && mar_ < closeT_)  { open_ = false; return MouthEvent::Closed; }
    return MouthEvent::None;
}

}
