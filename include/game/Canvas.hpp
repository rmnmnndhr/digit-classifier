#pragma once
#include "../core/GameObject.hpp"
#include <Eigen/Dense>
#include "imgui/imgui_impl_sdlrenderer3.h"
#include <cstdlib>
#include "simpleNN/simpleNN"
#include "Model.hpp"


class Canvas : public GameObject {

private:
    static constexpr int GRID_SIZE = 28;
    static constexpr int TILE_SIZE = 10;

    Eigen::Matrix<double, GRID_SIZE, GRID_SIZE> tiles;

    Model model{"assets/dataset/mnist.txt"};
public:
    Canvas(float x, float y);

    void update(float deltaTime) override;
    void draw(SDL_Renderer* renderer) override;

private:
    void drawTiles(SDL_Renderer* renderer);
    void drawUI();
};