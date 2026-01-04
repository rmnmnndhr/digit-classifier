#include "game/Canvas.hpp"
#include "core/InputManager.hpp"

char Canvas::label[8] = "";
char Canvas::epochs[32] = "";
char Canvas::modelName[32] = "";
char Canvas::learningRate[32] = "";
char Canvas::decayRate[32] = "";
char Canvas::momentum[32] = "";
char Canvas::datasetDir[32] = "";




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

    if (input.IsKeyPressed(SDL_SCANCODE_S)) 
    {
        if(Canvas::label[0] != '\0')
        {
            Eigen::MatrixXd flattenTile = Eigen::Map<Eigen::Matrix<double, 1, Eigen::Dynamic>>(tiles.data(), 1, tiles.size());
            this->model.saveSampleWithLabel(tiles, std::atoi(Canvas::label), std::string("assets/dataset/") + std::string(Canvas::datasetDir) + std::string(".bin"));
            tiles.setZero();
        }
        else
        {
            std::cout << "Input label" << std::endl;
        }
    }


    if (input.IsKeyPressed(SDL_SCANCODE_C)) 
    {
        tiles.setZero();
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

    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Dataset", "Dataset", Canvas::datasetDir, IM_ARRAYSIZE(Canvas::datasetDir), ImGuiInputTextFlags_CharsNoBlank);    
    
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Label", "Enter label", Canvas::label, IM_ARRAYSIZE(Canvas::label), ImGuiInputTextFlags_CharsDecimal);

    if (ImGui::Button("Save", ImVec2(280, 20)))
    {
        if(Canvas::label[0] != '\0')
        {
            Eigen::MatrixXd flattenTile = Eigen::Map<Eigen::Matrix<double, 1, Eigen::Dynamic>>(tiles.data(), 1, tiles.size());
            this->model.saveSampleWithLabel(tiles, std::atoi(Canvas::label), std::string("assets/dataset/") + std::string(Canvas::datasetDir) + std::string(".bin"));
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
    ImGui::InputTextWithHint("##Epoch", "Epochs", Canvas::epochs, IM_ARRAYSIZE(Canvas::epochs), ImGuiInputTextFlags_CharsDecimal);
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##LearninRate", "Learning Rate", Canvas::learningRate, IM_ARRAYSIZE(Canvas::learningRate), ImGuiInputTextFlags_CharsDecimal);
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##DecayRate", "Decay Rate", Canvas::decayRate, IM_ARRAYSIZE(Canvas::decayRate), ImGuiInputTextFlags_CharsDecimal);
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##Momentum", "Momentum", Canvas::momentum, IM_ARRAYSIZE(Canvas::momentum), ImGuiInputTextFlags_CharsDecimal);


    ImGui::BeginDisabled(isTraining);

    if (ImGui::Button("Train", ImVec2(280, 20)))
    {
        if (Canvas::epochs[0] != '\0' && Canvas::learningRate[0] != '\0' && Canvas::decayRate[0] != '\0' && Canvas::momentum[0] != '\0')
        {
            if (!isTraining )
            {
                isTraining = true;

                trainingThread = std::thread([this]() {
                    this->model.train(std::atoi(Canvas::epochs), std::atof(Canvas::learningRate),std::atof(Canvas::decayRate), std::atof(Canvas::momentum));
                    isTraining = false;
                });

                trainingThread.detach();
            }
        }
        else
        {
            std::cout << "Input the parameters" << std::endl;
        }

    }

    if (isTraining)
    {
        ImGui::Text("Training %d / %d epochs", model.getCurrentEpoch(), model.getTotalEpochs());
        ImGui::ProgressBar(float(model.getCurrentEpoch())/float(model.getTotalEpochs()), ImVec2(280,0));
    }

    if (ImPlot::BeginPlot("Metrics", ImVec2(280,200)))
    {
        std::lock_guard<std::mutex> lock(model.getMetricsMutex());

        const auto& losses = model.getLosses();
        const auto& accs   = model.getAccuracies();

        // Enable zoom & pan
        ImPlot::SetupAxes("Epoch", "Value");
        ImPlot::SetupAxisLimits(ImAxis_Y1, 0.0, 3.0, ImGuiCond_Always); // fix initial Y-axis
        ImPlot::SetupAxisLimitsConstraints(ImAxis_Y1, 0.0, 3.0);       // prevent zoom out beyond 0-3

        // X-axis auto-scroll with all points visible
        int totalPoints = losses.size();
        if(totalPoints > 100)
            ImPlot::SetupAxisLimits(ImAxis_X1, totalPoints - 100, totalPoints, ImGuiCond_Always);
        else
            ImPlot::SetupAxisLimits(ImAxis_X1, 0, 100, ImGuiCond_Always);

        if (!losses.empty())
            ImPlot::PlotLine("Loss", losses.data(), losses.size());
        if (!accs.empty())
            ImPlot::PlotLine("Accuracy", accs.data(), accs.size());

        ImPlot::EndPlot();
    }



    ImGui::EndDisabled();

    ImGui::Dummy(ImVec2(0, 40));
    ImGui::SetNextItemWidth(280);
    ImGui::InputTextWithHint("##ModelName", "Model Name", Canvas::modelName, IM_ARRAYSIZE(Canvas::modelName), ImGuiInputTextFlags_CharsNoBlank);
    
    if (ImGui::Button("Save Model", ImVec2(136, 20)))
    {
        if(Canvas::modelName[0] != '\0')
        {
            std::string path = std::string("assets/models/") + std::string(Canvas::modelName) + std::string(".bin");
            this->model.saveModel(path);
        }
        else
        {
            std::cout << "Input Model Name" << std::endl;
        }

    }
    ImGui::SameLine();

    if (ImGui::Button("Load Model", ImVec2(136, 20)))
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
        Eigen::MatrixXd flattenTile(1, 28*28);
        for(int r = 0; r < 28; ++r)
            for(int c = 0; c < 28; ++c)
                flattenTile(0, r*28 + c) = tiles(r, c);
        this->model.predict(flattenTile);
    }

    ImGui::Dummy(ImVec2(0, 350)); // vertical spacing
    ImGui::Separator();
    
    if (ImGui::Button("Clear", ImVec2(280, 20)))
    {
        tiles.setZero();
    }


    ImGui::End();
    
}

