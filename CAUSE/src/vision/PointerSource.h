#pragma once
#include "vision/FaceTracker.h"
#include "util/Smoothing.h"

namespace cause {

// Toda fonte de ponteiro (nariz, língua, olhos) entrega um deslocamento
// normalizado em relação ao ponto neutro: x,y em [-1, 1].
class PointerSource {
public:
    virtual ~PointerSource() = default;
    virtual void calibrate(const Landmarks& lm) = 0;
    virtual bool offset(const Landmarks& lm, Vec2& out) = 0;
    virtual const char* name() const = 0;
};

}
