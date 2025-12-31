#include "game/Canvas.hpp"
#include "core/InputManager.hpp"

Canvas::Canvas(float x, float y) {
    position = { x, y };

    // Initialize all tiles to black
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            tiles[r][c] = false;
        }
    }
}

void Canvas::update(float deltatime) {
    InputManager& input = InputManager::GetInstance();

    if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
        int mouseX, mouseY;
        input.GetMousePosition(mouseX, mouseY);

        int col = static_cast<int>((mouseX - position.x) / TILE_SIZE);
        int row = static_cast<int>((mouseY - position.y) / TILE_SIZE);

        if (row >= 0 && row < GRID_SIZE &&
            col >= 0 && col < GRID_SIZE) {
            tiles[row][col] = true; // turn tile white
        }
    }
}

void Canvas::draw(SDL_Renderer* renderer) {
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            SDL_FRect rect{
                position.x + c * TILE_SIZE,
                position.y + r * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };

            if (tiles[r][c]) {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // white
            } else {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);       // black
            }

            SDL_RenderFillRect(renderer, &rect);

            // Grid lines
            SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
            SDL_RenderRect(renderer, &rect);
        }
    }
}
