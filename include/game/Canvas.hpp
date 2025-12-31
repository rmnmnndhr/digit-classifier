#pragma once
#include "../core/GameObject.hpp"

class Canvas : public GameObject {
public:
    Canvas(float x, float y);

    void update(float deltaTime) override;
    void draw(SDL_Renderer* renderer) override;


private:
    static constexpr int GRID_SIZE = 8;
    static constexpr int TILE_SIZE = 32;

    bool tiles[GRID_SIZE][GRID_SIZE];
};