#pragma once
#include <cmath>

namespace cause {

struct Vec2 {
    float x = 0.f, y = 0.f;
};

// Média móvel exponencial: alpha perto de 1 = responde rápido (mais tremor).
class ExpSmoother {
public:
    explicit ExpSmoother(float alpha = 0.35f) : alpha_(alpha) {}
    Vec2 update(Vec2 v) {
        if (!init_) { s_ = v; init_ = true; }
        s_.x += alpha_ * (v.x - s_.x);
        s_.y += alpha_ * (v.y - s_.y);
        return s_;
    }
    void reset() { init_ = false; }
private:
    float alpha_;
    Vec2 s_;
    bool init_ = false;
};

// Zona morta radial: abaixo de `dz` retorna 0; acima, reescala suavemente a [0,1].
inline Vec2 applyDeadZone(Vec2 v, float dz) {
    float mag = std::sqrt(v.x * v.x + v.y * v.y);
    if (mag <= dz) return {0.f, 0.f};
    float scaled = (mag - dz) / (1.f - dz);
    if (scaled > 1.f) scaled = 1.f;
    float k = scaled / mag;
    return {v.x * k, v.y * k};
}

}
