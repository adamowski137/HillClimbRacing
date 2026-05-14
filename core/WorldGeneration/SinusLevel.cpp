#include "SinusLevel.hpp"
#include <array>
#include <cmath>
#include <cstddef>

std::array<float, Level::detailLevel> SinusLevel::generatePoints(float t) {
  std::array<float, detailLevel> result;
  for (size_t i = 0; i < result.size(); i++) {
    result[i] = sinf(t + i * 0.01f) * sinf(t + i * 0.01f) / 4.f;
  }

  return result;
}
