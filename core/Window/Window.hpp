#pragma once

#include "../Vehicles/VehicleInstance.hpp"
#include "../WorldGeneration/Level.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <cstdint>
#include <memory>
#include <string>
class Window {
public:
  Window(uint16_t width, uint16_t height, const std::string &title);
  ~Window();

  void run();

private:
  uint16_t m_width;
  uint16_t m_height;
  SDL_Window *m_window;
  SDL_Renderer *m_renderer;
  SDL_Texture *m_drawingTexture;
  std::unique_ptr<Level> m_currentLevel;
  std::unique_ptr<VehicleInstance> m_vehicle;

  void update(float dt);
  void renderLevel();
};
