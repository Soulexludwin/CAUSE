#pragma once
#include "vision/PointerSource.h"

namespace cause {

// TODO (marco 5): detectar a ponta da língua. Os 68 landmarks do dlib NÃO incluem a língua;
// opções: segmentação por cor dentro da ROI da boca, ou um modelo leve treinado (ONNX via OpenCV DNN).
class TongueSource : public PointerSource {
public:
    void calibrate(const Landmarks&) override {}
    bool offset(const Landmarks&, Vec2&) override { return false; }
    const char* name() const override { return "língua (não implementado)"; }
};

}
