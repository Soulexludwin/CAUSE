#pragma once
#include "vision/PointerSource.h"

namespace cause {

class NoseSource : public PointerSource {
public:
    explicit NoseSource(float scalePx) : scale_(scalePx) {}
    void calibrate(const Landmarks& lm) override;
    bool offset(const Landmarks& lm, Vec2& out) override;
    const char* name() const override { return "nariz"; }
private:
    float scale_;
    cv::Point2f neutral_{0, 0};
    bool calibrated_ = false;
};

}
