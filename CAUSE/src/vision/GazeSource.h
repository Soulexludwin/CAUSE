#pragma once
#include "vision/PointerSource.h"

namespace cause {

// TODO (marco 5): posição da íris/pupila relativa aos cantos do olho (ROI do olho + limiarização).
class GazeSource : public PointerSource {
public:
    void calibrate(const Landmarks&) override {}
    bool offset(const Landmarks&, Vec2&) override { return false; }
    const char* name() const override { return "olhos (não implementado)"; }
};

}
