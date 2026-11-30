#pragma once
#include <opencv2/opencv.hpp>

namespace cause {

class Camera {
public:
    bool open(int index, bool mirror);
    bool read(cv::Mat& frame);
private:
    cv::VideoCapture cap_;
    bool mirror_ = true;
};

}
