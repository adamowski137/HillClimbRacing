#pragma once
#include "Level.hpp"

class SinusLevel : public Level {
  virtual std::array<float, detailLevel> generatePoints(float t) override;
};
