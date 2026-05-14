#pragma once
#include "VehicleBase.hpp"
#include <memory>
class VehicleBuilder {
public:
  inline VehicleBuilder &withNewVehicle() {
    m_object = std::make_shared<VehicleBase>();
    return (*this);
  }
  inline VehicleBuilder &withMass(float mass) {
    m_object->m_mass = mass;
    return (*this);
  }
  inline VehicleBuilder &withAcceleration(float acc) {
    m_object->m_accelaration = acc;
    return (*this);
  }
  inline VehicleBuilder &withMaxSpeed(float speed) {
    m_object->m_maxSpeed = speed;
    return (*this);
  }
  inline VehicleBuilder &withEmissionRate(float emission) {
    m_object->m_emmisionRate = emission;
    return (*this);
  }

  inline std::shared_ptr<VehicleBase> build() { return m_object; }

private:
  std::shared_ptr<VehicleBase> m_object;
};
