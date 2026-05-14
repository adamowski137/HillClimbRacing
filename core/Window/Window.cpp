#include "Window.hpp"
#include "../Vehicles/VehicleBuilder.hpp"
#include "../WorldGeneration/SinusLevel.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_mouse.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <pthread.h>
#include <stdexcept>
#include <string>

Window::Window(uint16_t width, uint16_t height, const std::string &title)
    : m_width(width), m_height(height) {
#ifdef __APPLE__
  // GL 3.2 Core + GLSL 150
  SDL_GL_SetAttribute( // required on Mac OS
      SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
#elif __linux__
  // GL 3.2 Core + GLSL 150
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#elif _WIN32
  // GL 3.0 + GLSL 130
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
#endif
  m_currentLevel = std::make_unique<SinusLevel>();
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    throw(std::runtime_error("Failed to initialize SDL"));
  }
  m_window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED, m_width, m_height,
                              SDL_WINDOW_SHOWN);
  m_vehicle = std::make_unique<VehicleInstance>(VehicleBuilder()
                                                    .withNewVehicle()
                                                    .withMass(10.f)
                                                    .withAcceleration(2.f)
                                                    .withEmissionRate(1.f)
                                                    .withMaxSpeed(10.f)
                                                    .build());
  if (m_window == nullptr) {
    throw(std::runtime_error("Failed to create window"));
  }
  m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED);
  if (m_renderer == nullptr) {
    throw(std::runtime_error("Failed to create renderer"));
  }

  m_drawingTexture =
      SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA8888,
                        SDL_TEXTUREACCESS_TARGET, m_width, m_height);
  if (m_drawingTexture == nullptr) {
    throw(std::runtime_error("Failed to create texture"));
  }
}

Window::~Window() {
  SDL_DestroyTexture(m_drawingTexture);
  SDL_DestroyRenderer(m_renderer);
  SDL_DestroyWindow(m_window);
}

void Window::update(float dt) {
  m_vehicle->update(dt);
  // SDL_SetRenderTarget(m_renderer, m_drawingTexture);
  SDL_SetRenderTarget(m_renderer, nullptr);
  SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
  SDL_RenderClear(m_renderer);

  SDL_Rect rect;
  static float t = 0;
  rect.x = 100;
  rect.y = m_height / 2;
  rect.h = 100;
  rect.w = 100;
  SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
  renderLevel();
  SDL_RenderFillRect(m_renderer, &rect);
  SDL_RenderPresent(m_renderer);
}

void Window::renderLevel() {

  auto points = m_currentLevel->generatePoints(m_vehicle->getPosition().x);
  for (size_t i = 0; i < points.size() - 1; i++) {
    float globalX = i / (float)(points.size() - 2) * m_width;
    float globalX2 = (i + 1) / (float)(points.size() - 2) * m_width;
    float globalY = (1.f - points[i]) * m_height;
    float globalY2 = (1.f - points[(i + 1)]) * m_height;
    SDL_RenderDrawLine(m_renderer, globalX, globalY, globalX2, globalY2);
  }
}

void Window::run() {
  SDL_Event event;
  bool quit = false;
  float dt = 0.001f;
  while (!quit) {
    update(dt);
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_QUIT:
        quit = true;
        break;
      case SDL_KEYDOWN:
        if (event.key.keysym.sym == SDLK_RIGHT)
          m_vehicle->accelerate(dt, 1.f);
        if (event.key.keysym.sym == SDLK_LEFT)
          m_vehicle->accelerate(dt, -1.f);
        break;
      }
    }
  }
}
