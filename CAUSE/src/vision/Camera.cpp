#include "vision/Camera.h"

namespace cause {

bool Camera::open(int index, bool mirror) {
    mirror_ = mirror;
    cap_.open(index);
    if (cap_.isOpened()) {
        cap_.set(cv::CAP_PROP_FRAME_WIDTH, 640);
        cap_.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
    }
    return cap_.isOpened();
}

bool Camera::read(cv::Mat& frame) {
    if (!cap_.read(frame) || frame.empty()) return false;
    if (mirror_) cv::flip(frame, frame, 1);
    return true;
}

}
