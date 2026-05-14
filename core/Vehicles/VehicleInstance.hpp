#pragma once
#include "../Utils.hpp"
#include "VehicleBase.hpp"
#include <memory>

class VehicleInstance {
public:
  VehicleInstance(const std::shared_ptr<VehicleBase> &base);
  void accelerate(float dt, int direction);
  void update(float dt);
  inline Vec2 getPosition() { return m_position; }

private:
  std::shared_ptr<VehicleBase> m_base;
  float m_fuelLevel;
  Vec2 m_velocity;
  Vec2 m_position;
};
