#include "VehicleInstance.hpp"
#include <memory>

VehicleInstance::VehicleInstance(const std::shared_ptr<VehicleBase> &base)
    : m_base(base), m_fuelLevel(1.f), m_velocity(0.f) {}

void VehicleInstance::accelerate(float dt, int direction) {
  m_velocity += (direction * m_base->m_accelaration) * dt;
}

void VehicleInstance::update(float dt) {
  m_position += m_velocity * dt;
  m_velocity -= (m_velocity * 0.1f) * dt;
}
