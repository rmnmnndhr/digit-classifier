#pragma once
#include "../core/GameObject.hpp"
#include <Eigen/Dense>
#include "imgui/imgui_impl_sdlrenderer3.h"
#include "implot/implot.h"
#include <cstdlib>
#include "simpleNN/simpleNN"
#include "Model.hpp"
#include <thread>
#include <atomic>




class Canvas : public GameObject {

private:
    static constexpr int GRID_SIZE = 28;
    static constexpr int TILE_SIZE = 10;

    Eigen::Matrix<double, GRID_SIZE, GRID_SIZE> tiles;

    Model model{"assets/dataset/data.bin"};


    static char label[8]; 
    static char epochs[32]; 
    static char modelName[32];
    static char learningRate[32];
    static char decayRate[32];
    static char momentum[32];
    static char datasetDir[32];

    std::thread trainingThread;
    std::atomic<bool> isTraining{false};

public:
    Canvas(float x, float y);

    void update(float deltaTime) override;
    void draw(SDL_Renderer* renderer) override;

private:
    void drawTiles(SDL_Renderer* renderer);
    void drawUI();
};