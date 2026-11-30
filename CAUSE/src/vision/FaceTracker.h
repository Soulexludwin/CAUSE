#pragma once
#include <dlib/image_processing.h>
#include <dlib/image_processing/frontal_face_detector.h>
#include <opencv2/opencv.hpp>
#include <array>
#include <string>

namespace cause {

// Índices dos 68 landmarks do dlib (anatomia do usuário).
namespace lm {
constexpr int NOSE_TIP = 30;
constexpr int RIGHT_EYE = 36;  // 36..41 = olho direito do usuário
constexpr int LEFT_EYE  = 42;  // 42..47 = olho esquerdo do usuário
constexpr int MOUTH_INNER = 60; // 60..67
}

struct Landmarks {
    bool valid = false;
    std::array<cv::Point2f, 68> p;
};

class FaceTracker {
public:
    bool load(const std::string& modelPath);
    Landmarks track(const cv::Mat& bgr);   // usa o maior rosto do quadro
private:
    dlib::frontal_face_detector detector_ = dlib::get_frontal_face_detector();
    dlib::shape_predictor predictor_;
};

}
