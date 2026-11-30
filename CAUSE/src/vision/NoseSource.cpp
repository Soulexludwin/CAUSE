#include "vision/NoseSource.h"
#include <algorithm>

namespace cause {

void NoseSource::calibrate(const Landmarks& lm) {
    if (!lm.valid) return;
    neutral_ = lm.p[lm::NOSE_TIP];
    calibrated_ = true;
}

bool NoseSource::offset(const Landmarks& lm, Vec2& out) {
    if (!lm.valid) return false;
    if (!calibrated_) calibrate(lm);
    cv::Point2f d = lm.p[lm::NOSE_TIP] - neutral_;
    out.x = std::clamp(d.x / scale_, -1.f, 1.f);
    out.y = std::clamp(d.y / scale_, -1.f, 1.f);
    return true;
}

}
