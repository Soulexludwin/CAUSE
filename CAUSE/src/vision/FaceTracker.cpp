#include "vision/FaceTracker.h"
#include "util/Logger.h"
#include <cstring>

namespace cause {

// Converte cv::Mat (BGR 8 bits) para dlib sem usar <dlib/opencv.h>,
// que depende da API C do OpenCV (removida no OpenCV 5).
static dlib::array2d<dlib::bgr_pixel> toDlib(const cv::Mat& bgr) {
    dlib::array2d<dlib::bgr_pixel> img;
    img.set_size(bgr.rows, bgr.cols);
    for (int r = 0; r < bgr.rows; ++r)
        std::memcpy(&img[r][0], bgr.ptr(r), (size_t)bgr.cols * 3);
    return img;
}

bool FaceTracker::load(const std::string& modelPath) {
    try {
        dlib::deserialize(modelPath) >> predictor_;
        return true;
    } catch (const std::exception& e) {
        logError(std::string("Falha ao carregar modelo de landmarks: ") + e.what());
        return false;
    }
}

Landmarks FaceTracker::track(const cv::Mat& frame) {
    Landmarks out;
    if (frame.empty()) return out;

    cv::Mat bgr = frame;
    if (bgr.type() != CV_8UC3) {
        if (bgr.channels() == 1) cv::cvtColor(frame, bgr, cv::COLOR_GRAY2BGR);
        else if (bgr.channels() == 4) cv::cvtColor(frame, bgr, cv::COLOR_BGRA2BGR);
        else return out;
    }

    // Detecta em imagem reduzida (mais rápido), mas mapeia de volta.
    const float scale = 0.5f;
    cv::Mat small;
    cv::resize(bgr, small, cv::Size(), scale, scale);
    auto smallImg = toDlib(small);
    auto faces = detector_(smallImg);
    if (faces.empty()) return out;

    dlib::rectangle best = faces[0];
    for (auto& r : faces) if (r.area() > best.area()) best = r;

    dlib::rectangle full(
        (long)(best.left() / scale), (long)(best.top() / scale),
        (long)(best.right() / scale), (long)(best.bottom() / scale));
    auto img = toDlib(bgr);
    auto shape = predictor_(img, full);
    for (int i = 0; i < 68; ++i)
        out.p[i] = cv::Point2f((float)shape.part(i).x(), (float)shape.part(i).y());
    out.valid = true;
    return out;
}

}
