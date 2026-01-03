#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "Renderer.hpp"
#include <iostream>
#include "InputManager.hpp"
#include "TextureManager.hpp"
#include "imgui/imgui_impl_sdl3.h"
#include "imgui/imgui_impl_sdlrenderer3.h"


//game
#include "../game/Canvas.hpp"


class Engine 
{
public:
    Engine();
    ~Engine();
    bool init(const char* title, int width, int height);
    void run();

private:
    bool load();
    void update();
    void render();

private:
    SDL_Window* window;
    Renderer* renderer;
    bool running;
    TextureManager* textureManager;

    Uint32 lastFrameTime = 0;

private:
    Canvas* canvas;
};
