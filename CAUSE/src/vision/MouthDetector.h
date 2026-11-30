#pragma once
#include "vision/FaceTracker.h"

namespace cause {

enum class MouthEvent { None, Opened, Closed };

class MouthDetector {
public:
    MouthDetector(float marOpen, float marClose) : openT_(marOpen), closeT_(marClose) {}
    MouthEvent update(const Landmarks& lm);
    float lastMar() const { return mar_; }
private:
    float openT_, closeT_;
    bool open_ = false;
    float mar_ = 0;
};

}
