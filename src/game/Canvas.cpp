#include "game/Canvas.hpp"
#include "core/InputManager.hpp"


Canvas::Canvas(float x, float y) {
    position = { x, y };

    // Initialize all tiles to black
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            tiles(r, c) = 0.0;
        }
    }
}

void Canvas::update(float deltatime) {
    InputManager& input = InputManager::GetInstance();

    if (input.IsMouseButtonDown(SDL_BUTTON_LEFT)) {
        int mouseX, mouseY;
        input.GetMousePosition(mouseX, mouseY);

        int centerCol = static_cast<int>((mouseX - position.x) / TILE_SIZE);
        int centerRow = static_cast<int>((mouseY - position.y) / TILE_SIZE);

        const int radius = 2;       
        const float strength = 0.05f;

        for (int r = centerRow - radius; r <= centerRow + radius; ++r) {
            for (int c = centerCol - radius; c <= centerCol + radius; ++c) {
                if (r >= 0 && r < GRID_SIZE && c >= 0 && c < GRID_SIZE) {
                    // compute distance to cursor
                    float dist = std::sqrt(float(r - centerRow) * (r - centerRow) +
                                           float(c - centerCol) * (c - centerCol));
                    

                    if (dist <= radius) {
                        // linear falloff
                        float intensity = strength * (1.0f - dist / radius);
                        tiles(r, c) = std::min(tiles(r, c) + static_cast<double>(intensity), 1.0);
                    }
                }
            }
        }
    }
}

void Canvas::draw(SDL_Renderer* renderer) 
{
    this->drawTiles(renderer);
    this->drawUI();
}

void Canvas::drawTiles(SDL_Renderer* renderer)
{
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            SDL_FRect rect{
                position.x + c * TILE_SIZE,
                position.y + r * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE
            };

            if (tiles(r, c) > 0.0) {
                SDL_SetRenderDrawColor(renderer, 255*tiles(r, c), 255*tiles(r, c), 255*tiles(r, c), 255); // white
            } else {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);       // black
            }

            SDL_RenderFillRect(renderer, &rect);
            //Grid lines
            SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
            SDL_RenderRect(renderer, &rect);

        }
    }
}

void Canvas::drawUI() 
{
    ImGuiIO& io = ImGui::GetIO();

    ImVec2 windowSize(300, 780);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    float xPos = io.DisplaySize.x - windowSize.x - 10.0f;
    float yPos = 10.0f;                                   
    ImGui::SetNextWindowPos(ImVec2(xPos, yPos), ImGuiCond_Always);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar;
    
    ImGui::Begin(" ", nullptr, flags);
    
    static char label[8] = ""; 
    static char epochs[32] = ""; 
    static char modelName[32] = ""; 

    
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Label", "Enter digit here", label, IM_ARRAYSIZE(label), ImGuiInputTextFlags_CharsDecimal);

    if (ImGui::Button("Save", ImVec2(280, 20)))
    {
        if(label[0] != '\0')
        {
            int index = 0;
            Eigen::MatrixXd flattenTile = Eigen::Map<Eigen::Matrix<double, 1, Eigen::Dynamic>>(tiles.data(), 1, tiles.size());
            this->model.saveSampleWithLabel(tiles, std::atoi(label), "assets/dataset/data.txt");
            tiles.setZero();
        }
        else
        {
            std::cout << "Input label" << std::endl;
        }

    }


    ImGui::Dummy(ImVec2(0, 40));
    ImGui::Separator();

    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Epoch", "Epochs", epochs, IM_ARRAYSIZE(epochs), ImGuiInputTextFlags_CharsDecimal);

    if (ImGui::Button("Train", ImVec2(280, 20)))
    {
        if(epochs[0] != '\0')
        {
            this->model.train(std::atoi(epochs));
        }
        else
        {
            std::cout << "Input Epoch" << std::endl;
        }

    }

    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##ModelName", "Model Name", modelName, IM_ARRAYSIZE(modelName), ImGuiInputTextFlags_CharsNoBlank);
    
    if (ImGui::Button("Save Model", ImVec2(120, 20)))
    {
        if(modelName[0] != '\0')
        {
            std::string path = std::string("assets/models/") + std::string(modelName) + std::string(".bin");
            this->model.saveModel(path);
        }
        else
        {
            std::cout << "Input Model Name" << std::endl;
        }

    }
    ImGui::SameLine();

    if (ImGui::Button("Load Model", ImVec2(120, 20)))
    {
        if(modelName[0] != '\0')
        {
            std::string path = std::string("assets/models/") + std::string(modelName) + std::string(".bin");
            this->model.loadModel(path);
        }
        else
        {
            std::cout << "Input Model Name" << std::endl;
        }

    }


    ImGui::Dummy(ImVec2(0, 40)); // vertical spacing
    ImGui::Separator();

    if (ImGui::Button("Predict", ImVec2(280, 20)))
    {
        Eigen::MatrixXd flattenTile = Eigen::Map<Eigen::Matrix<double, 1, Eigen::Dynamic>>(tiles.data(), 1, tiles.size());
        std::cout << flattenTile << std::endl;
        this->model.predict(flattenTile);
    }

    ImGui::Dummy(ImVec2(0, 20)); // vertical spacing
    ImGui::Separator();
    
    if (ImGui::Button("Clear", ImVec2(280, 20)))
    {
        tiles.setZero();
    }

    ImGui::End();
}

