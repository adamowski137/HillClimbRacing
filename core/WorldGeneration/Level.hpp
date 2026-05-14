#pragma once

#include <array>
class Level {
protected:
  static constexpr std::size_t detailLevel = 100;

public:
  virtual std::array<float, detailLevel> generatePoints(float t) = 0;

private:
};
